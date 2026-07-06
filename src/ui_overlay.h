#ifndef UI_OVERLAY_H
#define UI_OVERLAY_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>

struct UIOverlay {
    TTF_Font* font = nullptr;
    bool visible = true;
    SDL_Rect panelRect{10, 10, 260, 340};
};

inline bool uiInit(UIOverlay& ui, SDL_Renderer* renderer) {
    if (TTF_Init() != 0) {
        return false;
    }
    ui.font = TTF_OpenFont("/System/Library/Fonts/Supplemental/Arial.ttf", 14);
    return ui.font != nullptr;
}

inline void uiShutdown(UIOverlay& ui) {
    if (ui.font) {
        TTF_CloseFont(ui.font);
        ui.font = nullptr;
    }
    TTF_Quit();
}

inline void uiDrawText(SDL_Renderer* renderer, TTF_Font* font, const std::string& text, int x, int y, SDL_Color color) {
    if (!renderer || !font || text.empty()) {
        return;
    }
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if (!surface) {
        return;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture) {
        SDL_Rect dst{x, y, surface->w, surface->h};
        SDL_RenderCopy(renderer, texture, nullptr, &dst);
        SDL_DestroyTexture(texture);
    }
    SDL_FreeSurface(surface);
}

inline void uiDrawPanel(SDL_Renderer* renderer, const UIOverlay& ui) {
    if (!renderer || !ui.visible) {
        return;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_RenderFillRect(renderer, &ui.panelRect);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 120);
    SDL_RenderDrawRect(renderer, &ui.panelRect);
}

#endif
