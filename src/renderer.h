#ifndef RENDERER_H
#define RENDERER_H

#include <cstdint>
#include <vector>

class Renderer {
public:
    struct Config {
        uint32_t width = 1280;
        uint32_t height = 720;
        double zoom = 1.5;
        double centerX = -0.75;
        double centerY = 0.0;
        int functionIndex = 0;
        int colorIndex = 1;
        int scalingIndex = 1;
        int maxIterations = 256;
        float scale = 1.0f;
        float time = 0.0f;
        float absX = 0.0f;
        float absY = 0.0f;
        float power = 2.0f;
        bool usePreview = false;
        bool showControls = true;
        uint32_t previewScale = 2;
        uint32_t tileSize = 64;
    };

    Renderer(uint32_t width, uint32_t height);
    ~Renderer();

    void render(const Config& config, uint32_t* pixelBuffer);
    void resizeBuffer(uint32_t width, uint32_t height);

private:
    uint32_t width, height;
};

#endif // RENDERER_H
