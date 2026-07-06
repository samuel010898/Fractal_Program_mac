#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include "renderer.h"
#include "ui_overlay.h"

static void drawSlider(SDL_Renderer* renderer, const SDL_Rect& rect, float value, float minValue, float maxValue, const std::string& label) {
    SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
    SDL_RenderDrawRect(renderer, &rect);

    const float t = (value - minValue) / std::max(1e-6f, maxValue - minValue);
    const int knobX = rect.x + static_cast<int>(std::clamp(t, 0.0f, 1.0f) * static_cast<float>(rect.w - 12));
    SDL_Rect knob{knobX, rect.y + 2, 12, rect.h - 4};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &knob);
}

static void drawButton(SDL_Renderer* renderer, TTF_Font* font, const SDL_Rect& rect, const std::string& label, bool active) {
    SDL_SetRenderDrawColor(renderer, active ? 80 : 40, active ? 120 : 60, active ? 180 : 90, 255);
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 180);
    SDL_RenderDrawRect(renderer, &rect);

    if (font && !label.empty()) {
        SDL_Color color{255, 255, 255, 255};
        SDL_Surface* surface = TTF_RenderUTF8_Blended(font, label.c_str(), color);
        if (surface) {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                const int x = rect.x + std::max(4, (rect.w - surface->w) / 2);
                const int y = rect.y + std::max(2, (rect.h - surface->h) / 2);
                SDL_Rect dst{x, y, surface->w, surface->h};
                SDL_RenderCopy(renderer, texture, nullptr, &dst);
                SDL_DestroyTexture(texture);
            }
            SDL_FreeSurface(surface);
        }
    }
}

static SDL_Rect makeRect(const SDL_Rect& panel, int x, int y, int w, int h) {
    return SDL_Rect{panel.x + x, panel.y + y, w, h};
}

int main() {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return -1;
    }

    // Configuration
    uint32_t windowWidth = 1280;
    uint32_t windowHeight = 720;
    
    Renderer::Config config;
    config.width = windowWidth;
    config.height = windowHeight;
    
    // Create window
    SDL_Window* window = SDL_CreateWindow(
        "Fractal Explorer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        windowWidth,
        windowHeight,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    
    if (!window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }

    // Create renderer for software rendering
    SDL_Renderer* sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (!sdlRenderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // Create texture for pixel buffer
    SDL_Texture* texture = SDL_CreateTexture(
        sdlRenderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        windowWidth,
        windowHeight
    );
    
    if (!texture) {
        std::cerr << "SDL_CreateTexture failed: " << SDL_GetError() << std::endl;
        SDL_DestroyRenderer(sdlRenderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // Create renderer
    Renderer renderer(windowWidth, windowHeight);

    UIOverlay ui;
    const bool uiReady = uiInit(ui, sdlRenderer);
    if (!uiReady) {
        std::cerr << "TTF init failed; controls will be disabled" << std::endl;
    }
    
    // Allocate pixel buffer
    uint32_t* pixelBuffer = new uint32_t[windowWidth * windowHeight];
    
    // Timing
    auto startTime = std::chrono::high_resolution_clock::now();
    auto lastInputTime = startTime;
    double elapsedTime = 0.0;
    bool paused = false;
    float pausedTime = 0.0f;
    
    // State tracking
    bool running = true;
    bool needsRedraw = true;
    bool isPanning = false;
    int lastMouseX = 0;
    int lastMouseY = 0;
    enum class ActiveSlider { None, AbsX, AbsY, Power, Scale, Iterations } activeSlider = ActiveSlider::None;
    
    uint64_t frameCount = 0;
    auto fpsTime = std::chrono::high_resolution_clock::now();
    
    while (running) {
        ui.panelRect.x = 10;
        ui.panelRect.y = 10;
        const int panelWidth = static_cast<int>(windowWidth / 4u);
        const int panelHeight = static_cast<int>(windowHeight / 2u);
        ui.panelRect.w = std::clamp(panelWidth, 180, 320);
        ui.panelRect.h = std::clamp(panelHeight, 220, 360);

        // Calculate elapsed time
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = currentTime - startTime;
        
        if (!paused) {
            elapsedTime = elapsed.count();
        }
        
        config.time = paused ? pausedTime : elapsedTime;
        
        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                    
                case SDL_WINDOWEVENT:
                    if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
                        windowWidth = event.window.data1;
                        windowHeight = event.window.data2;
                        
                        // Recreate texture
                        SDL_DestroyTexture(texture);
                        texture = SDL_CreateTexture(
                            sdlRenderer,
                            SDL_PIXELFORMAT_ARGB8888,
                            SDL_TEXTUREACCESS_STREAMING,
                            windowWidth,
                            windowHeight
                        );
                        
                        // Reallocate pixel buffer
                        delete[] pixelBuffer;
                        pixelBuffer = new uint32_t[windowWidth * windowHeight];
                        
                        config.width = windowWidth;
                        config.height = windowHeight;
                        renderer.resizeBuffer(windowWidth, windowHeight);
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    break;
                    
                case SDL_MOUSEWHEEL:
                {
                    int mx, my;
                    SDL_GetMouseState(&mx, &my);

                    const double prevZoom = config.zoom;
                    const double zoomSensitivity = (SDL_GetModState() & KMOD_SHIFT) ? 0.08 : 0.16;
                    const double zoomDelta = event.wheel.y > 0 ? zoomSensitivity : -zoomSensitivity;
                    const double zoomFactor = std::exp(zoomDelta);
                    double nextZoom = config.zoom * zoomFactor;
                    if (!std::isfinite(nextZoom)) {
                        nextZoom = (zoomDelta > 0.0) ? std::numeric_limits<double>::max() : std::numeric_limits<double>::denorm_min();
                    }
                    if (nextZoom < std::numeric_limits<double>::denorm_min()) {
                        nextZoom = std::numeric_limits<double>::denorm_min();
                    }

                    const double aspectRatio = static_cast<double>(windowWidth) / static_cast<double>(windowHeight);
                    const double worldX = config.centerX + (2.0 * mx / static_cast<double>(windowWidth) - 1.0) * prevZoom * aspectRatio;
                    const double worldY = config.centerY + (2.0 * my / static_cast<double>(windowHeight) - 1.0) * prevZoom;

                    config.zoom = nextZoom;
                    config.centerX = worldX - (2.0 * mx / static_cast<double>(windowWidth) - 1.0) * config.zoom * aspectRatio;
                    config.centerY = worldY - (2.0 * my / static_cast<double>(windowHeight) - 1.0) * config.zoom;

                    config.usePreview = true;
                    lastInputTime = std::chrono::high_resolution_clock::now();
                    needsRedraw = true;
                    break;
                }

                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        if (config.showControls) {
                            const int mx = event.button.x;
                            const int my = event.button.y;
                            const SDL_Rect& panel = ui.panelRect;
                            if (mx >= panel.x && mx <= panel.x + panel.w && my >= panel.y && my <= panel.y + panel.h) {
                                const int buttonW = std::max(70, (panel.w - 24 - 8) / 2);
                                const int sliderW = panel.w - 24;
                                const SDL_Rect prevFractalRect = makeRect(panel, 12, 40, buttonW, 20);
                                const SDL_Rect nextFractalRect = makeRect(panel, 12 + buttonW + 8, 40, buttonW, 20);
                                const SDL_Rect prevColorRect = makeRect(panel, 12, 68, buttonW, 20);
                                const SDL_Rect nextColorRect = makeRect(panel, 12 + buttonW + 8, 68, buttonW, 20);
                                const SDL_Rect prevScaleRect = makeRect(panel, 12, 96, buttonW, 20);
                                const SDL_Rect nextScaleRect = makeRect(panel, 12 + buttonW + 8, 96, buttonW, 20);
                                const SDL_Rect resetRect = makeRect(panel, 12, 124, buttonW, 20);
                                const SDL_Rect pauseRect = makeRect(panel, 12 + buttonW + 8, 124, buttonW, 20);
                                const SDL_Rect hideRect = makeRect(panel, 12, 152, panel.w - 24, 20);
                                const SDL_Rect absXRect = makeRect(panel, 12, 184, sliderW, 10);
                                const SDL_Rect absYRect = makeRect(panel, 12, 204, sliderW, 10);
                                const SDL_Rect powerRect = makeRect(panel, 12, 224, sliderW, 10);
                                const SDL_Rect scaleRect = makeRect(panel, 12, 244, sliderW, 10);
                                const SDL_Rect iterRect = makeRect(panel, 12, 264, sliderW, 10);

                                auto click = [&](const SDL_Rect& rect) { return mx >= rect.x && mx <= rect.x + rect.w && my >= rect.y && my <= rect.y + rect.h; };
                                if (click(prevFractalRect)) { config.functionIndex--; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(nextFractalRect)) { config.functionIndex++; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(prevColorRect)) { config.colorIndex--; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(nextColorRect)) { config.colorIndex++; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(prevScaleRect)) { config.scalingIndex--; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(nextScaleRect)) { config.scalingIndex++; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(resetRect)) { config.zoom = 1.5; config.centerX = -0.75; config.centerY = 0.0; config.absX = 0.0f; config.absY = 0.0f; config.power = 2.0f; config.scale = 1.0f; config.maxIterations = 256; needsRedraw = true; config.usePreview = true; lastInputTime = std::chrono::high_resolution_clock::now(); }
                                else if (click(pauseRect)) { paused = !paused; if (paused) pausedTime = elapsedTime; }
                                else if (click(hideRect)) { config.showControls = false; }
                                else if (click(absXRect)) { activeSlider = ActiveSlider::AbsX; }
                                else if (click(absYRect)) { activeSlider = ActiveSlider::AbsY; }
                                else if (click(powerRect)) { activeSlider = ActiveSlider::Power; }
                                else if (click(scaleRect)) { activeSlider = ActiveSlider::Scale; }
                                else if (click(iterRect)) { activeSlider = ActiveSlider::Iterations; }
                                else { isPanning = false; }
                            } else {
                                isPanning = true;
                                lastMouseX = event.button.x;
                                lastMouseY = event.button.y;
                            }
                        } else {
                            isPanning = true;
                            lastMouseX = event.button.x;
                            lastMouseY = event.button.y;
                        }
                    }
                    break;

                case SDL_MOUSEBUTTONUP:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        isPanning = false;
                        activeSlider = ActiveSlider::None;
                    }
                    break;

                case SDL_MOUSEMOTION:
                    if (activeSlider != ActiveSlider::None) {
                        const int mx = event.motion.x;
                        const SDL_Rect& panel = ui.panelRect;
                        const int sliderW = panel.w - 24;
                        const SDL_Rect absXRect = makeRect(panel, 12, 184, sliderW, 10);
                        const SDL_Rect absYRect = makeRect(panel, 12, 204, sliderW, 10);
                        const SDL_Rect powerRect = makeRect(panel, 12, 224, sliderW, 10);
                        const SDL_Rect scaleRect = makeRect(panel, 12, 244, sliderW, 10);
                        const SDL_Rect iterRect = makeRect(panel, 12, 264, sliderW, 10);
                        if (activeSlider == ActiveSlider::AbsX) {
                            config.absX = std::clamp((mx - absXRect.x) / static_cast<float>(std::max(1, absXRect.w)), 0.0f, 1.0f);
                        } else if (activeSlider == ActiveSlider::AbsY) {
                            config.absY = std::clamp((mx - absYRect.x) / static_cast<float>(std::max(1, absYRect.w)), 0.0f, 1.0f);
                        } else if (activeSlider == ActiveSlider::Power) {
                            config.power = 0.5f + std::clamp((mx - powerRect.x) / static_cast<float>(std::max(1, powerRect.w)), 0.0f, 1.0f) * 6.0f;
                        } else if (activeSlider == ActiveSlider::Scale) {
                            config.scale = 0.1f + std::clamp((mx - scaleRect.x) / static_cast<float>(std::max(1, scaleRect.w)), 0.0f, 1.0f) * 10.0f;
                        } else if (activeSlider == ActiveSlider::Iterations) {
                            config.maxIterations = std::max(1, static_cast<int>(16 + std::clamp((mx - iterRect.x) / static_cast<float>(std::max(1, iterRect.w)), 0.0f, 1.0f) * 2048.0f));
                        }
                        needsRedraw = true;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                    } else if (isPanning) {
                        const int dx = event.motion.x - lastMouseX;
                        const int dy = event.motion.y - lastMouseY;
                        lastMouseX = event.motion.x;
                        lastMouseY = event.motion.y;

                        const double aspectRatio = static_cast<double>(windowWidth) / static_cast<double>(windowHeight);
                        const double panScaleX = (2.0 * config.zoom * aspectRatio) / static_cast<double>(windowWidth);
                        const double panScaleY = (2.0 * config.zoom) / static_cast<double>(windowHeight);

                        config.centerX -= dx * panScaleX;
                        config.centerY -= dy * panScaleY;

                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    break;
                    
                case SDL_KEYDOWN:
                {
                    SDL_Keycode key = event.key.keysym.sym;
                    
                    if (key == SDLK_ESCAPE) {
                        running = false;
                    }
                    else if (key == SDLK_F11) {
                        Uint32 flags = SDL_GetWindowFlags(window);
                        bool fullscreen = flags & SDL_WINDOW_FULLSCREEN_DESKTOP;
                        SDL_SetWindowFullscreen(window, fullscreen ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
                    }
                    else if (key == SDLK_HOME || key == SDLK_DELETE) {
                        config.zoom = 1.5;
                        config.centerX = -0.75;
                        config.centerY = 0.0;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_LEFT) {
                        config.functionIndex--;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_RIGHT) {
                        config.functionIndex++;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_UP) {
                        config.colorIndex++;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_DOWN) {
                        config.colorIndex--;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_PAGEUP) {
                        config.scalingIndex++;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_PAGEDOWN) {
                        config.scalingIndex--;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_MINUS || key == SDLK_KP_MINUS) {
                        config.maxIterations--;
                        if (config.maxIterations < 1) config.maxIterations = 1;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_EQUALS || key == SDLK_KP_PLUS) {
                        config.maxIterations++;
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_COMMA) {
                        if (config.scale <= 1.0f) {
                            config.scale *= 0.8f;
                        } else {
                            config.scale -= 1.0f;
                        }
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_PERIOD) {
                        if (config.scale < 1.0f) {
                            config.scale /= 0.8f;
                        } else {
                            config.scale += 1.0f;
                        }
                        config.usePreview = true;
                        lastInputTime = std::chrono::high_resolution_clock::now();
                        needsRedraw = true;
                    }
                    else if (key == SDLK_SPACE) {
                        paused = !paused;
                        if (paused) {
                            pausedTime = elapsedTime;
                        }
                    }
                    else if (key == SDLK_t) {
                        config.showControls = !config.showControls;
                    }
                    break;
                }
            }
        }
        
        const auto now = std::chrono::high_resolution_clock::now();
        if (config.usePreview && std::chrono::duration<double>(now - lastInputTime).count() > 0.15) {
            config.usePreview = false;
            needsRedraw = true;
        }

        // Render if needed
        if (needsRedraw) {
            renderer.render(config, pixelBuffer);
            needsRedraw = false;
        }
        
        // Update texture and display
        SDL_UpdateTexture(texture, nullptr, pixelBuffer, windowWidth * sizeof(uint32_t));
        SDL_RenderCopy(sdlRenderer, texture, nullptr, nullptr);

        if (config.showControls && ui.font) {
            uiDrawPanel(sdlRenderer, ui);
            SDL_Color white{255, 255, 255, 255};
            SDL_Color cyan{120, 220, 255, 255};

            const int buttonW = std::max(70, (ui.panelRect.w - 24 - 8) / 2);
            const int sliderW = ui.panelRect.w - 24;
            const int labelY = ui.panelRect.y + 12;

            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12, 40, buttonW, 20), "Prev Fractal", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12 + buttonW + 8, 40, buttonW, 20), "Next Fractal", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12, 68, buttonW, 20), "Prev Color", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12 + buttonW + 8, 68, buttonW, 20), "Next Color", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12, 96, buttonW, 20), "Prev Scale", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12 + buttonW + 8, 96, buttonW, 20), "Next Scale", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12, 124, buttonW, 20), "Reset", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12 + buttonW + 8, 124, buttonW, 20), paused ? "Resume" : "Pause", false);
            drawButton(sdlRenderer, ui.font, makeRect(ui.panelRect, 12, 152, ui.panelRect.w - 24, 20), "Hide Controls", false);

            drawSlider(sdlRenderer, makeRect(ui.panelRect, 12, 184, sliderW, 10), config.absX, 0.0f, 1.0f, "absX");
            drawSlider(sdlRenderer, makeRect(ui.panelRect, 12, 204, sliderW, 10), config.absY, 0.0f, 1.0f, "absY");
            drawSlider(sdlRenderer, makeRect(ui.panelRect, 12, 224, sliderW, 10), config.power, 0.5f, 6.5f, "power");
            drawSlider(sdlRenderer, makeRect(ui.panelRect, 12, 244, sliderW, 10), config.scale, 0.1f, 10.0f, "scale");
            drawSlider(sdlRenderer, makeRect(ui.panelRect, 12, 264, sliderW, 10), static_cast<float>(config.maxIterations), 16.0f, 2048.0f, "iters");

            uiDrawText(sdlRenderer, ui.font, "Controls", ui.panelRect.x + 12, labelY, cyan);
            uiDrawText(sdlRenderer, ui.font, "absX", ui.panelRect.x + 12, ui.panelRect.y + 168, white);
            uiDrawText(sdlRenderer, ui.font, "absY", ui.panelRect.x + 12, ui.panelRect.y + 188, white);
            uiDrawText(sdlRenderer, ui.font, "Power", ui.panelRect.x + 12, ui.panelRect.y + 208, white);
            uiDrawText(sdlRenderer, ui.font, "Scale", ui.panelRect.x + 12, ui.panelRect.y + 228, white);
            uiDrawText(sdlRenderer, ui.font, "Iterations", ui.panelRect.x + 12, ui.panelRect.y + 248, white);
            uiDrawText(sdlRenderer, ui.font, "Zoom: " + std::ostringstream{[&]() { std::ostringstream ss; ss << std::scientific << std::setprecision(3) << config.zoom; return ss.str(); }()}.str(), ui.panelRect.x + 12, ui.panelRect.y + 282, white);
            uiDrawText(sdlRenderer, ui.font, "Fractal: " + std::to_string(config.functionIndex), ui.panelRect.x + 12, ui.panelRect.y + 300, white);
            uiDrawText(sdlRenderer, ui.font, "Color: " + std::to_string(config.colorIndex), ui.panelRect.x + 12, ui.panelRect.y + 318, white);
            uiDrawText(sdlRenderer, ui.font, "Scaling: " + std::to_string(config.scalingIndex), ui.panelRect.x + 12, ui.panelRect.y + 336, white);
        }
        SDL_RenderPresent(sdlRenderer);
        
        // FPS tracking
        frameCount++;
        const auto frameNow = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> fpsDelta = frameNow - fpsTime;
        if (fpsDelta.count() >= 1.0) {
            std::ostringstream zoomStream;
            zoomStream << std::scientific << std::setprecision(3) << config.zoom;
            std::string title = "Fractal Explorer - FPS: " + std::to_string(frameCount) +
                              " | Zoom: " + zoomStream.str() +
                              " | Iterations: " + std::to_string(config.maxIterations) +
                              " | Function: " + std::to_string(config.functionIndex % 46);
            SDL_SetWindowTitle(window, title.c_str());
            frameCount = 0;
            fpsTime = frameNow;
        }
    }

    // Cleanup
    if (ui.font) {
        uiShutdown(ui);
    }
    delete[] pixelBuffer;
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(sdlRenderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
