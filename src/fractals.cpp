#include "fractals.h"
#include <cmath>
#include <algorithm>

namespace Fractals {

const double ESCAPE2 = 16.0;
const double ESCAPE2_JULIA = 4.0;

// Helper function: log2
inline double log2(double x) {
    return std::log(x) / std::log(2.0);
}

// Mandelbrot and variants
float mandelbrot(DVec2 c, DVec2 z, const float absX, const float absY, float power, bool orbitTrap, int maxIter) {
    const double logBail = std::log(ESCAPE2);
    double minDist = 1e9;
    int i = 0;
    
    const float absXAmount = std::clamp(absX, 0.0f, 1.0f);
    const float absYAmount = std::clamp(absY, 0.0f, 1.0f);

    for (; i < maxIter; ++i) {
        const double zx = z.x;
        const double zy = z.y;
        z.x = (1.0f - absXAmount) * zx + absXAmount * std::abs(zx);
        z.y = (1.0f - absYAmount) * zy + absYAmount * std::abs(zy);
        
        // z = z^power + c
        if (power == 2.0f) {
            z = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y) + c;
        } else if (power == -2.0f) {
            // Tricorn: conjugate instead of power
            z = DVec2(z.x * z.x - z.y * z.y, -2.0 * z.x * z.y) + c;
        } else {
            double r = z.length();
            double angle = std::atan2(z.y, z.x);
            r = std::pow(r, power);
            angle *= power;
            z = DVec2(r * std::cos(angle), r * std::sin(angle)) + c;
        }
        
        minDist = std::min(minDist, z.length());
        if (z.length2() > ESCAPE2) break;
    }
    
    if (orbitTrap) {
        return std::exp(float(-minDist * 5.0f));
    }
    
    if (i == maxIter) return 0.0f;
    
    double mag2 = z.length2();
    double mu = i + 1.0 - log2(log2(mag2) / logBail);
    float normalized = (mu + 1.0f) / (maxIter + 4.0f);
    return std::clamp(normalized, 0.0f, 1.0f);
}

float multibrot(DVec2 c, float power, int maxIter) {
    DVec2 z(0.0, 0.0);
    
    for (int i = 0; i < maxIter; i++) {
        double r = z.length();
        double a = std::atan2(z.y, z.x);
        r = std::pow(r, power);
        a *= power;
        z = DVec2(r * std::cos(a), r * std::sin(a)) + c;
        if (z.length2() > ESCAPE2) return float(i) / maxIter;
    }
    return 0.0f;
}

float celticMandelbrot(DVec2 c, int maxIter) {
    DVec2 z(0.0, 0.0);
    const double ESCAPE2_LOCAL = 4.0;
    
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(std::abs(z.x * z.x - z.y * z.y),
                  2.0 * z.x * z.y) + c;
        if (z.length2() > ESCAPE2_LOCAL) return float(i) / maxIter;
    }
    return 0.0f;
}

float tricorn(DVec2 c, int maxIter) {
    return mandelbrot(c, DVec2(0, 0), 0, 0, -2.0f, false, maxIter);
}

float burningShip(DVec2 c, int maxIter) {
    return mandelbrot(c, DVec2(0, 0), 1, 1, 2.0f, false, maxIter);
}

float julia(DVec2 z, DVec2 c, int maxIter) {
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y) + c;
        if (z.length2() > ESCAPE2_JULIA) return float(i) / maxIter;
    }
    return 0.0f;
}

float orbitAngle(DVec2 c, int maxIter) {
    DVec2 z(0.0, 0.0);
    double sum = 0.0;
    
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y) + c;
        sum += std::atan2(z.y, z.x);
        if (z.length2() > 4.0) break;
    }
    
    return float(std::fmod(sum * 0.1, 1.0));
}

float boxTrap(DVec2 c, int maxIter) {
    DVec2 z(0.0, 0.0);
    double dmin = 1e9;
    
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y) + c;
        dmin = std::min(dmin, std::max(std::abs(z.x), std::abs(z.y)));
        if (z.length2() > 4.0) break;
    }
    
    return std::exp(float(-dmin * 4.0f));
}

float mandelbrotOrbitTrap(DVec2 c, int maxIter) {
    return mandelbrot(c, DVec2(0, 0), 0, 0, 2.0f, true, maxIter);
}

float ikeda(DVec2 z, int maxIter) {
    for (int i = 0; i < maxIter; i++) {
        double t = 0.4 - 6.0 / (1.0 + z.dot(z));
        z = DVec2(1.0 + z.x * std::cos(t) - z.y * std::sin(t),
                  z.x * std::sin(t) + z.y * std::cos(t));
    }
    return float(std::fmod(z.length(), 1.0));
}

float henon(DVec2 z, int maxIter) {
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(1.0 - 1.4 * z.x * z.x + z.y,
                  0.3 * z.x);
    }
    return float(std::fmod(z.length(), 1.0));
}

float lissajous(DVec2 p, float time, int maxIter) {
    double x = std::sin(3.0 * p.x + time);
    double y = std::sin(4.0 * p.y);
    return float(0.5 + 0.5 * x * y);
}

float lyapunov(DVec2 p, int maxIter) {
    double a = p.x * 1.5 + 2.5;
    double b = p.y * 1.5 + 2.5;
    const int transient = 100;
    const int measured = 100;
    
    double x = 0.5;
    double sum = 0.0;
    for (int i = 0; i < transient + measured; i++) {
        double r = (i % 2 == 0) ? a : b;
        x = r * x * (1.0 - x);
        if (i >= transient) {
            double deriv = r * (1.0 - 2.0 * x);
            sum += std::log(std::abs(deriv) + 1e-10);
        }
    }
    double lambda = sum / measured;
    lambda = std::clamp(lambda, -10.0, 10.0);
    return float((lambda + 5.0) / 10.0);
}

float collatz(DVec2 z, int maxIter) {
    const double bailout = 1e-3;
    const double max_mag = 1e6;
    
    for (int i = 0; i < maxIter; i++) {
        double arg = 3.14159265359 * z.x;
        double cos_term = std::cos(arg) * std::cosh(3.14159265359 * z.y);
        double sin_term = std::sin(arg) * std::sinh(3.14159265359 * z.y);
        
        DVec2 term1 = DVec2(2.0, 0.0) * 0.25 + z * 1.75;
        DVec2 term2 = (DVec2(2.0, 0.0) * 0.25 + z * 1.25) * DVec2(cos_term, -sin_term);
        z = term1 - term2;
        
        double mag2 = z.length2();
        if (mag2 < bailout * bailout) return float(i) / maxIter;
        if (mag2 > max_mag * max_mag) return float(i) / maxIter;
    }
    return 0.0f;
}

float biomorph(DVec2 c, int maxIter) {
    DVec2 z(0.0, 0.0);
    const double escape_re = 5.0;
    const double escape_im = 5.0;
    
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y) + c;
        if (std::abs(z.x) > escape_re || std::abs(z.y) > escape_im) {
            double mu = i - log2(log2(std::max(std::abs(z.x), std::abs(z.y))));
            return float(std::clamp(mu / maxIter, 0.0, 1.0));
        }
    }
    return 0.0f;
}

float phoenix(DVec2 c, int maxIter) {
    DVec2 z(0.0, 0.0);
    DVec2 prev_z(0.0, 0.0);
    DVec2 param(0.5667, -0.5);
    
    for (int i = 0; i < maxIter; i++) {
        DVec2 z_new = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y) + c + param * prev_z;
        prev_z = z;
        z = z_new;
        if (z.length2() > 4.0) {
            double mu = i - log2(log2(z.length2()));
            return float(std::clamp(mu / maxIter, 0.0, 1.0));
        }
    }
    return 0.0f;
}

float magnet1(DVec2 c, int maxIter) {
    DVec2 z(0.0, 0.0);
    
    for (int i = 0; i < maxIter; i++) {
        DVec2 z2 = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y);
        DVec2 denom = z2 - DVec2(1.0, 0.0);
        
        if (denom.length2() < 1e-10) return float(i) / maxIter;
        
        z = (z2 + c) / denom;
        if (z.length2() > 4.0) return float(i) / maxIter;
    }
    return 0.0f;
}

float nova(DVec2 c, int maxIter) {
    DVec2 z = c;
    
    for (int i = 0; i < maxIter; i++) {
        DVec2 z2 = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y);
        DVec2 z3 = DVec2(z2.x * z.x - z2.y * z.y, z2.x * z.y + z2.y * z.x);
        DVec2 f = z3 - DVec2(1.0, 0.0);
        DVec2 df = z2 * 3.0;
        
        double denom = df.length2();
        if (denom < 1e-10) return float(i) / maxIter;
        
        z = z - DVec2((f.x * df.x + f.y * df.y) / denom, (f.y * df.x - f.x * df.y) / denom) + c;
        if (z.length2() > 16.0) return float(i) / maxIter;
    }
    return 0.0f;
}

float tetration(DVec2 c, int maxIter) {
    DVec2 z = c;
    
    for (int i = 0; i < maxIter; i++) {
        if (z.length2() > 100.0) return float(i) / maxIter;
        
        // z = c^z approximation
        double r = z.length();
        double angle = std::atan2(z.y, z.x);
        double mag = std::exp(angle * c.y - z.y * c.x);
        angle = angle * c.x + z.y * c.x;
        z = DVec2(mag * std::cos(angle), mag * std::sin(angle));
    }
    return 0.0f;
}

float gingerbreadman(DVec2 z, int maxIter) {
    for (int i = 0; i < maxIter; i++) {
        z = DVec2(1.0 - z.y + std::abs(z.x), z.x);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return float(std::fmod(z.length(), 1.0));
}

float duffing(DVec2 z, int maxIter) {
    for (int i = 0; i < maxIter; i++) {
        double x_new = z.y;
        double y_new = -0.5 * z.x + 2.75 * z.y * (1.0 - z.y * z.y);
        z = DVec2(x_new, y_new);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return float(std::fmod(z.length(), 1.0));
}

float tinkerbell(DVec2 z, int maxIter) {
    const double a = 0.9, b = -0.6013, c = 2.0, d = 0.50;
    
    for (int i = 0; i < maxIter; i++) {
        double x_new = z.x * z.x - z.y * z.y + a * z.x + b * z.y;
        double y_new = 2.0 * z.x * z.y + c * z.x + d * z.y;
        z = DVec2(x_new, y_new);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return float(std::fmod(z.length(), 1.0));
}

float gumowski_mira(DVec2 z, int maxIter) {
    const double mu = 5.0;
    
    for (int i = 0; i < maxIter; i++) {
        double g = mu * z.x / (1.0 + z.x * z.x);
        double x_new = z.y + g;
        double y_new = g - z.x;
        z = DVec2(x_new, y_new);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return float(std::fmod(z.length(), 1.0));
}

float peter_de_jong(DVec2 z, int maxIter) {
    const double a = 2.24, b = -0.65, c = -2.43, d = -0.652;
    
    for (int i = 0; i < maxIter; i++) {
        double x_new = std::sin(a * z.y) - std::cos(b * z.x);
        double y_new = std::sin(c * z.x) - std::cos(d * z.y);
        z = DVec2(x_new, y_new);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return float(std::fmod(z.length() / 4.0, 1.0));
}

float clifford(DVec2 z, int maxIter) {
    const double a = -1.4, b = -1.6, c = 1.0, d = -0.7;
    
    for (int i = 0; i < maxIter; i++) {
        double x_new = std::sin(a * z.y) + c * std::cos(a * z.x);
        double y_new = std::sin(b * z.x) + d * std::cos(b * z.y);
        z = DVec2(x_new, y_new);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return float(std::fmod(z.length() / 4.0, 1.0));
}

float hopalong(DVec2 z, int maxIter) {
    const double a = -11.0, b = 0.5, c = -0.5;
    
    for (int i = 0; i < maxIter; i++) {
        double sign = (z.y > 0) ? 1.0 : -1.0;
        double x_new = z.y - sign * std::sqrt(std::abs(b * z.x - c));
        double y_new = a - z.x;
        z = DVec2(x_new, y_new);
        if (z.length2() > 1e6) return float(i) / maxIter;
    }
    return float(std::fmod(z.length() / 100.0, 1.0));
}

float apollonian_gasket(DVec2 z, int maxIter) {
    for (int i = 0; i < maxIter; i++) {
        double r = z.length();
        if (r < 0.001) return 0.0f;
        
        z = z / (r * r) - DVec2(0.5, 0.5);
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return 0.0f;
}

float kleinian(DVec2 z, int maxIter) {
    const double c_x = -0.83, c_y = 0.0;
    
    for (int i = 0; i < maxIter; i++) {
        double x = z.x;
        double y = z.y;
        
        if (x > 0) x = 1.0 - x;
        else x = -1.0 - x;
        
        double r = 1.0 / (x * x + y * y);
        z = DVec2(c_x + r * x, c_y + r * y);
        
        if (z.length2() > 100.0) return float(i) / maxIter;
    }
    return 0.0f;
}

// Simplenoise function
float hash(float x, float y) {
    return std::sin(x * 12.9898f + y * 78.233f) * 43758.5453f;
}

float valueNoise(DVec2 p) {
    DVec2 i = DVec2(std::floor(p.x), std::floor(p.y));
    DVec2 f = DVec2(p.x - i.x, p.y - i.y);
    
    float a = hash(i.x, i.y);
    float b = hash(i.x + 1, i.y);
    float c = hash(i.x, i.y + 1);
    float d = hash(i.x + 1, i.y + 1);
    
    f = DVec2(f.x * f.x * (3.0 - 2.0 * f.x), f.y * f.y * (3.0 - 2.0 * f.y));
    
    return a * (1.0 - f.x) * (1.0 - f.y) +
           b * f.x * (1.0 - f.y) +
           c * (1.0 - f.x) * f.y +
           d * f.x * f.y;
}

float fractal_noise(DVec2 p, int maxIter) {
    float result = 0.0f;
    float amplitude = 1.0f;
    float frequency = 1.0f;
    float max_value = 0.0f;
    
    for (int i = 0; i < maxIter / 8; i++) {
        result += amplitude * valueNoise(p * frequency);
        max_value += amplitude;
        amplitude *= 0.5f;
        frequency *= 2.0f;
    }
    
    return result / max_value;
}

float worley(DVec2 p, int maxIter) {
    DVec2 cell = DVec2(std::floor(p.x), std::floor(p.y));
    float minDist = 1e10;
    
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            DVec2 neighbor = cell + DVec2(x, y);
            float f = hash(neighbor.x, neighbor.y);
            DVec2 point = neighbor + DVec2(f, hash(neighbor.x + 0.1f, neighbor.y + 0.1f));
            
            double dist = (p - point).length();
            minDist = std::min(minDist, (float)dist);
        }
    }
    
    return std::clamp(1.0f - minDist, 0.0f, 1.0f);
}

float newton(DVec2 z, int maxIter) {
    const double EPS = 1e-6;
    
    for (int i = 0; i < maxIter; i++) {
        DVec2 z2 = DVec2(z.x * z.x - z.y * z.y, 2.0 * z.x * z.y);
        DVec2 z3 = DVec2(z2.x * z.x - z2.y * z.y, z2.x * z.y + z2.y * z.x);
        
        DVec2 f = z3 - DVec2(1.0, 0.0);
        DVec2 fp = z2 * 3.0;
        
        double denom = fp.dot(fp);
        if (denom < EPS) return float(i) / maxIter;
        
        z = z - DVec2((f.x * fp.x + f.y * fp.y) / denom, (f.y * fp.x - f.x * fp.y) / denom);
    }
    
    return 1.0f;
}

}
