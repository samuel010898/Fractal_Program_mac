#include "colormaps.h"
#include <algorithm>

namespace ColorMaps {

RGB grayscale(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return RGB(t, t, t);
}

RGB brightnessToColor(float v, float minVal, float maxVal) {
    if (maxVal <= minVal) return RGB(1, 0, 0);
    if (v < minVal) return RGB(1.0f, 1.0f, 0.0f);
    if (v > maxVal) return RGB(0.0f, 1.0f, 1.0f);
    
    float x = (v - minVal) / (maxVal - minVal);
    float t = x * 7.0f;
    int seg = static_cast<int>(t);
    float f = t - seg;
    
    float r = 0, g = 0, b = 0;
    switch (seg) {
        case 0: b = f; break;
        case 1: b = 1.0f; g = f; break;
        case 2: g = 1.0f; b = 1.0f - f; break;
        case 3: g = 1.0f; r = f; break;
        case 4: r = 1.0f; g = 1.0f - f; break;
        case 5: r = 1.0f; b = f; break;
        case 6: r = 1.0f; g = f; b = 1.0f; break;
        default: return RGB(0.5f, 0.5f, 0.5f);
    }
    return RGB(r, g, b);
}

RGB hsv2rgb(float h, float s, float v) {
    h = std::fmod(h, 1.0f);
    if (h < 0) h += 1.0f;
    
    float c = v * s;
    float hp = h * 6.0f;
    float x = c * (1.0f - std::abs(std::fmod(hp, 2.0f) - 1.0f));
    
    float r = 0, g = 0, b = 0;
    if (hp < 1.0f) { r = c; g = x; }
    else if (hp < 2.0f) { r = x; g = c; }
    else if (hp < 3.0f) { g = c; b = x; }
    else if (hp < 4.0f) { g = x; b = c; }
    else if (hp < 5.0f) { r = x; b = c; }
    else { r = c; b = x; }
    
    float m = v - c;
    return RGB(r + m, g + m, b + m);
}

RGB colorDistance(float v) {
    return RGB(
        0.5f + 0.5f * std::cos(3.0f + v * 15.0f),
        0.5f + 0.5f * std::cos(1.0f + v * 15.0f),
        0.5f + 0.5f * std::cos(5.0f + v * 15.0f)
    );
}

// Viridis colormap
RGB viridis(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    
    if (t < 0.25f) {
        float x = t / 0.25f;
        return RGB(0.267f + x * 0.100f, 0.004f + x * 0.331f, 0.329f + x * 0.298f);
    } else if (t < 0.5f) {
        float x = (t - 0.25f) / 0.25f;
        return RGB(0.367f + x * 0.173f, 0.335f + x * 0.263f, 0.627f - x * 0.096f);
    } else if (t < 0.75f) {
        float x = (t - 0.5f) / 0.25f;
        return RGB(0.540f + x * 0.319f, 0.598f + x * 0.265f, 0.531f - x * 0.208f);
    } else {
        float x = (t - 0.75f) / 0.25f;
        return RGB(0.859f + x * 0.141f, 0.863f + x * 0.137f, 0.323f + x * 0.677f);
    }
}

// Plasma colormap
RGB plasma(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    
    if (t < 0.25f) {
        float x = t / 0.25f;
        return RGB(0.050f + x * 0.180f, 0.030f + x * 0.215f, 0.529f + x * 0.278f);
    } else if (t < 0.5f) {
        float x = (t - 0.25f) / 0.25f;
        return RGB(0.230f + x * 0.311f, 0.245f + x * 0.285f, 0.807f - x * 0.204f);
    } else if (t < 0.75f) {
        float x = (t - 0.5f) / 0.25f;
        return RGB(0.541f + x * 0.405f, 0.530f + x * 0.339f, 0.603f - x * 0.434f);
    } else {
        float x = (t - 0.75f) / 0.25f;
        return RGB(0.946f + x * 0.054f, 0.869f + x * 0.131f, 0.169f + x * 0.831f);
    }
}

// Magma colormap
RGB magma(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    
    if (t < 0.25f) {
        float x = t / 0.25f;
        return RGB(0.001f + x * 0.141f, 0.000f + x * 0.110f, 0.044f + x * 0.310f);
    } else if (t < 0.5f) {
        float x = (t - 0.25f) / 0.25f;
        return RGB(0.141f + x * 0.401f, 0.110f + x * 0.315f, 0.354f + x * 0.295f);
    } else if (t < 0.75f) {
        float x = (t - 0.5f) / 0.25f;
        return RGB(0.542f + x * 0.320f, 0.425f + x * 0.330f, 0.649f - x * 0.288f);
    } else {
        float x = (t - 0.75f) / 0.25f;
        return RGB(0.862f + x * 0.138f, 0.755f + x * 0.245f, 0.361f + x * 0.639f);
    }
}

// Hot colormap
RGB hot(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    
    float r, g, b;
    if (t < 0.375f) {
        r = t / 0.375f;
        g = 0.0f;
        b = 0.0f;
    } else if (t < 0.75f) {
        r = 1.0f;
        g = (t - 0.375f) / 0.375f;
        b = 0.0f;
    } else {
        r = 1.0f;
        g = 1.0f;
        b = (t - 0.75f) / 0.25f;
    }
    return RGB(r, g, b);
}

// Coolwarm colormap
RGB coolwarm(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    
    float r, g, b;
    if (t < 0.5f) {
        float x = t / 0.5f;
        r = (1.0f - x) * 0.230f;
        g = (1.0f - x) * 0.299f;
        b = (1.0f - x) * 0.754f + x * 1.0f;
    } else {
        float x = (t - 0.5f) / 0.5f;
        r = x * 0.706f + (1.0f - x) * 1.0f;
        g = x * 0.016f + (1.0f - x) * 1.0f;
        b = (1.0f - x) * 1.0f;
    }
    return RGB(r, g, b);
}

// Twilight colormap
RGB twilight(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    
    if (t < 0.5f) {
        float x = t / 0.5f;
        return RGB(0.480f + x * 0.359f, 0.000f + x * 0.331f, 0.540f + x * 0.262f);
    } else {
        float x = (t - 0.5f) / 0.5f;
        return RGB(0.839f + x * 0.161f, 0.331f + x * 0.176f, 0.802f - x * 0.262f);
    }
}

// Binary colormap (black and white)
RGB binary(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return (t < 0.5f) ? RGB(0, 0, 0) : RGB(1, 1, 1);
}

// Histogram equalized colormap
RGB histogramEqualized(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    float x = std::sqrt(t);
    return RGB(x, x, x);
}

// Scaling functions
float scaleLinear(float v, float minVal, float maxVal) {
    if (maxVal <= minVal) return 0.0f;
    return std::clamp((v - minVal) / (maxVal - minVal), 0.0f, 1.0f);
}

float scalePower(float v, float power, float minVal, float maxVal) {
    float x = scaleLinear(v, minVal, maxVal);
    return std::pow(x, power);
}

float scaleLogarithmic(float v, float scale, float minVal, float maxVal) {
    float x = scaleLinear(v, minVal, maxVal);
    return std::log(1.0f + x * (std::exp(scale) - 1.0f)) / std::log(std::exp(scale));
}

float scaleExponential(float v, float scale, float minVal, float maxVal) {
    float x = scaleLinear(v, minVal, maxVal);
    return (std::exp(x * scale) - 1.0f) / (std::exp(scale) - 1.0f);
}

float scaleSqrt(float v) {
    return std::sqrt(std::clamp(v, 0.0f, 1.0f));
}

}
