#ifndef COLORMAPS_H
#define COLORMAPS_H

#include <cmath>
#include <cstddef>
#include <cstdint>

struct RGB {
    float r, g, b;

    RGB() : r(0), g(0), b(0) {}
    RGB(float r, float g, float b) : r(r), g(g), b(b) {}

    uint32_t toARGB() const {
        uint32_t ir = static_cast<uint32_t>(std::fmin(r * 255.0f, 255.0f));
        uint32_t ig = static_cast<uint32_t>(std::fmin(g * 255.0f, 255.0f));
        uint32_t ib = static_cast<uint32_t>(std::fmin(b * 255.0f, 255.0f));
        return 0xFF000000 | (ir << 16) | (ig << 8) | ib;
    }
};

namespace ColorMaps {
    struct ColorMapDescriptor {
        const char* name;
        RGB (*evaluator)(float);
    };

    struct ScalingDescriptor {
        const char* name;
        float (*evaluator)(float, float, float, float);
    };

    // Basic colormaps
    RGB grayscale(float t);
    RGB brightnessToColor(float v, float minVal = 0.0f, float maxVal = 1.0f);
    RGB hsv2rgb(float h, float s = 1.0f, float v = 1.0f);
    RGB colorDistance(float v);

    // Perceptually uniform colormaps
    RGB viridis(float t);
    RGB plasma(float t);
    RGB magma(float t);
    RGB hot(float t);
    RGB coolwarm(float t);
    RGB twilight(float t);
    RGB binary(float t);
    RGB histogramEqualized(float t);

    // Scaling functions
    float scaleLinear(float v, float minVal = 0.0f, float maxVal = 1.0f);
    float scalePower(float v, float power, float minVal = 0.0f, float maxVal = 1.0f);
    float scaleLogarithmic(float v, float scale, float minVal = 0.0f, float maxVal = 1.0f);
    float scaleExponential(float v, float scale, float minVal = 0.0f, float maxVal = 1.0f);
    float scaleSqrt(float v);

    inline RGB brightnessToColorAdapter(float v) {
        return brightnessToColor(v, 0.0f, 1.0f);
    }

    inline RGB hsv2rgbAdapter(float v) {
        return hsv2rgb(v, 1.0f, 1.0f);
    }

    inline float scaleLinearAdapter(float v, float, float, float) {
        return scaleLinear(v, 0.0f, 1.0f);
    }

    inline float scaleSqrtAdapter(float v, float, float, float) {
        return scaleSqrt(v);
    }

    inline constexpr ColorMapDescriptor colorMapDescriptors[] = {
        {"Grayscale", grayscale},
        {"Gradient", brightnessToColorAdapter},
        {"HSV", hsv2rgbAdapter},
        {"Distance", colorDistance},
        {"Viridis", viridis},
        {"Plasma", plasma},
        {"Magma", magma},
        {"Hot", hot},
        {"Coolwarm", coolwarm},
        {"Twilight", twilight},
        {"Binary", binary},
        {"Histogram", histogramEqualized},
    };

    inline constexpr ScalingDescriptor scalingDescriptors[] = {
        {"Linear", scaleLinearAdapter},
        {"Power", scalePower},
        {"Log", scaleLogarithmic},
        {"Exp", scaleExponential},
        {"Sqrt", scaleSqrtAdapter},
    };

    inline constexpr std::size_t colorMapDescriptorCount = sizeof(colorMapDescriptors) / sizeof(colorMapDescriptors[0]);
    inline constexpr std::size_t scalingDescriptorCount = sizeof(scalingDescriptors) / sizeof(scalingDescriptors[0]);
}

#endif // COLORMAPS_H
