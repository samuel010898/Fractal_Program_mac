#include "renderer.h"
#include "fractals.h"
#include "colormaps.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <thread>
#include <vector>

Renderer::Renderer(uint32_t width, uint32_t height) : width(width), height(height) {}

Renderer::~Renderer() = default;

void Renderer::resizeBuffer(uint32_t w, uint32_t h) {
    width = w;
    height = h;
}

static inline DVec2 screenToComplex(uint32_t px, uint32_t py, uint32_t width, uint32_t height,
                                    double zoom, double centerX, double centerY) {
    const double aspectRatio = static_cast<double>(width) / static_cast<double>(height);
    const double y = (2.0 * py / static_cast<double>(height) - 1.0) * zoom;
    const double x = (2.0 * px / static_cast<double>(width) - 1.0) * zoom * aspectRatio;
    return DVec2(centerX + x, centerY + y);
}

static inline float computeFractal(int findex, DVec2 c, const Renderer::Config& config) {
    const int index = findex % static_cast<int>(Fractals::fractalDescriptorCount);
    Fractals::FractalParameters params;
    params.absX = config.absX;
    params.absY = config.absY;
    params.power = config.power;
    params.time = config.time;
    return Fractals::fractalDescriptors[index].evaluator(c, params, config.maxIterations);
}

static inline float applyScaling(float v, int sindex, float scale) {
    const int index = sindex % static_cast<int>(ColorMaps::scalingDescriptorCount);
    const auto& descriptor = ColorMaps::scalingDescriptors[index];
    return descriptor.evaluator(v, scale, 0.0f, 1.0f);
}

static inline RGB getColor(float v, int cindex) {
    const int index = cindex % static_cast<int>(ColorMaps::colorMapDescriptorCount);
    const auto& descriptor = ColorMaps::colorMapDescriptors[index];
    return descriptor.evaluator(v);
}

void Renderer::render(const Config& config, uint32_t* pixelBuffer) {
    const uint32_t renderWidth = std::max(1u, config.width);
    const uint32_t renderHeight = std::max(1u, config.height);
    const bool usePreview = config.usePreview && config.previewScale > 1;
    const uint32_t effectiveWidth = usePreview ? std::max(1u, renderWidth / config.previewScale) : renderWidth;
    const uint32_t effectiveHeight = usePreview ? std::max(1u, renderHeight / config.previewScale) : renderHeight;
    const uint32_t tileSize = std::max(16u, std::min(256u, config.tileSize));
    const uint32_t tilesX = (effectiveWidth + tileSize - 1) / tileSize;
    const uint32_t tilesY = (effectiveHeight + tileSize - 1) / tileSize;
    const uint32_t totalTiles = tilesX * tilesY;

    std::vector<uint32_t> renderBuffer(effectiveWidth * effectiveHeight, 0u);
    std::atomic<uint32_t> nextTile{0};

    const uint32_t threadCount = std::max(1u, std::min<std::uint32_t>(
        std::max(1u, std::thread::hardware_concurrency()), totalTiles));

    auto worker = [&](uint32_t) {
        while (true) {
            const uint32_t tileIndex = nextTile.fetch_add(1, std::memory_order_relaxed);
            if (tileIndex >= totalTiles) {
                break;
            }

            const uint32_t tileY = tileIndex / tilesX;
            const uint32_t tileX = tileIndex % tilesX;
            const uint32_t startY = tileY * tileSize;
            const uint32_t endY = std::min(effectiveHeight, startY + tileSize);
            const uint32_t startX = tileX * tileSize;
            const uint32_t endX = std::min(effectiveWidth, startX + tileSize);

            for (uint32_t y = startY; y < endY; ++y) {
                for (uint32_t x = startX; x < endX; ++x) {
                    DVec2 c = screenToComplex(x, y, effectiveWidth, effectiveHeight,
                                              config.zoom, config.centerX, config.centerY);
                    float v = computeFractal(config.functionIndex, c, config);
                    v = applyScaling(v, config.scalingIndex, config.scale);
                    RGB color = getColor(v, config.colorIndex);
                    renderBuffer[y * effectiveWidth + x] = color.toARGB();
                }
            }
        }
    };

    if (threadCount > 1 && totalTiles > 1) {
        std::vector<std::thread> workers;
        workers.reserve(threadCount);
        for (uint32_t i = 0; i < threadCount; ++i) {
            workers.emplace_back(worker, i);
        }
        for (auto& thread : workers) {
            thread.join();
        }
    } else {
        worker(0);
    }

    if (usePreview) {
        for (uint32_t y = 0; y < renderHeight; ++y) {
            for (uint32_t x = 0; x < renderWidth; ++x) {
                const uint32_t srcX = (x * effectiveWidth) / renderWidth;
                const uint32_t srcY = (y * effectiveHeight) / renderHeight;
                pixelBuffer[y * renderWidth + x] = renderBuffer[srcY * effectiveWidth + srcX];
            }
        }
    } else {
        for (uint32_t y = 0; y < renderHeight; ++y) {
            for (uint32_t x = 0; x < renderWidth; ++x) {
                pixelBuffer[y * renderWidth + x] = renderBuffer[y * effectiveWidth + x];
            }
        }
    }
}
