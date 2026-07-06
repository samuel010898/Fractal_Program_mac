#ifndef FRACTALS_H
#define FRACTALS_H

#include <algorithm>
#include <cmath>
#include <cstddef>

// Double-precision 2D vector
struct DVec2 {
    double x, y;
    DVec2() : x(0), y(0) {}
    DVec2(double x, double y) : x(x), y(y) {}

    DVec2 operator+(const DVec2& v) const { return DVec2(x + v.x, y + v.y); }
    DVec2 operator-(const DVec2& v) const { return DVec2(x - v.x, y - v.y); }
    DVec2 operator*(double s) const { return DVec2(x * s, y * s); }
    DVec2 operator*(const DVec2& v) const { return DVec2(x * v.x, y * v.y); }
    DVec2 operator/(double s) const { return DVec2(x / s, y / s); }
    DVec2 operator/(const DVec2& v) const { return DVec2(x / v.x, y / v.y); }

    double dot(const DVec2& v) const { return x * v.x + y * v.y; }
    double length() const { return std::sqrt(x * x + y * y); }
    double length2() const { return x * x + y * y; }
};

static inline DVec2 operator*(double s, const DVec2& v) {
    return DVec2(v.x * s, v.y * s);
}

// Namespace for fractal calculation functions
namespace Fractals {
    struct FractalParameters {
        float absX = 0.0f;
        float absY = 0.0f;
        float power = 2.0f;
        float time = 0.0f;
        float juliaX = 0.355f;
        float juliaY = 0.355f;
    };

    struct FractalDescriptor {
        const char* name;
        float (*evaluator)(DVec2, const FractalParameters&, int);
    };

    // Core Mandelbrot with variants
    float mandelbrot(DVec2 c, DVec2 z, const float absX, const float absY, float power, bool orbitTrap, int maxIter);

    // Extended Mandelbrot variants
    float multibrot(DVec2 c, float power, int maxIter);
    float celticMandelbrot(DVec2 c, int maxIter);
    float tricorn(DVec2 c, int maxIter);
    float burningShip(DVec2 c, int maxIter);

    // Julia sets
    float julia(DVec2 z, DVec2 c, int maxIter);

    // Orbit-based variants
    float orbitAngle(DVec2 c, int maxIter);
    float boxTrap(DVec2 c, int maxIter);
    float mandelbrotOrbitTrap(DVec2 c, int maxIter);

    // Dynamical systems
    float ikeda(DVec2 z, int maxIter);
    float henon(DVec2 z, int maxIter);
    float lissajous(DVec2 p, float time, int maxIter);
    float lyapunov(DVec2 p, int maxIter);
    float collatz(DVec2 z, int maxIter);
    float biomorph(DVec2 c, int maxIter);
    float phoenix(DVec2 c, int maxIter);
    float magnet1(DVec2 c, int maxIter);
    float nova(DVec2 c, int maxIter);
    float tetration(DVec2 c, int maxIter);
    float gingerbreadman(DVec2 z, int maxIter);
    float duffing(DVec2 z, int maxIter);
    float tinkerbell(DVec2 z, int maxIter);
    float gumowski_mira(DVec2 z, int maxIter);
    float peter_de_jong(DVec2 z, int maxIter);
    float clifford(DVec2 z, int maxIter);
    float hopalong(DVec2 z, int maxIter);
    float apollonian_gasket(DVec2 z, int maxIter);
    float kleinian(DVec2 z, int maxIter);

    // Noise-based
    float fractal_noise(DVec2 p, int maxIter);
    float worley(DVec2 p, int maxIter);

    // Newton method
    float newton(DVec2 z, int maxIter);

    inline float evaluateMandelbrot(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), p.absX, p.absY, p.power, false, maxIter);
    }

    inline float evaluateMandelbrotOrbitTrap(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return mandelbrotOrbitTrap(c, maxIter);
    }

    inline float evaluateBurningShip(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), p.absX, p.absY, 2.0f, false, maxIter);
    }

    inline float evaluateTricorn(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), p.absX, p.absY, -2.0f, false, maxIter);
    }

    inline float evaluateJulia(DVec2 c, const FractalParameters& p, int maxIter) {
        return julia(c, DVec2(p.juliaX, p.juliaY), maxIter);
    }

    inline float evaluateJuliaOrbit(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(DVec2(p.juliaX, p.juliaY), c, p.absX, p.absY, 2.0f, true, maxIter);
    }

    inline float evaluateMultibrot(DVec2 c, const FractalParameters& p, int maxIter) {
        return multibrot(c, p.power, maxIter);
    }

    inline float evaluateCeltic(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return celticMandelbrot(c, maxIter);
    }

    inline float evaluateOrbitAngle(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return orbitAngle(c, maxIter);
    }

    inline float evaluateBoxTrap(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return boxTrap(c, maxIter);
    }

    inline float evaluateIkeda(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return ikeda(c, maxIter);
    }

    inline float evaluateHenon(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return henon(c, maxIter);
    }

    inline float evaluateLissajous(DVec2 c, const FractalParameters& p, int maxIter) {
        return lissajous(c, p.time, maxIter);
    }

    inline float evaluateLyapunov(DVec2 c, const FractalParameters& p, int maxIter) {
        return lyapunov(c, maxIter);
    }

    inline float evaluateCollatz(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return collatz(c, maxIter);
    }

    inline float evaluateBiomorph(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return biomorph(c, maxIter);
    }

    inline float evaluatePhoenix(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return phoenix(c, maxIter);
    }

    inline float evaluateMagnet1(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return magnet1(c, maxIter);
    }

    inline float evaluateNova(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return nova(c, maxIter);
    }

    inline float evaluateTetration(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return tetration(c, maxIter);
    }

    inline float evaluateGingerbreadman(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return gingerbreadman(c, maxIter);
    }

    inline float evaluateDuffing(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return duffing(c, maxIter);
    }

    inline float evaluateTinkerbell(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return tinkerbell(c, maxIter);
    }

    inline float evaluateGumowskiMira(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return gumowski_mira(c, maxIter);
    }

    inline float evaluatePeterDeJong(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return peter_de_jong(c, maxIter);
    }

    inline float evaluateClifford(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return clifford(c, maxIter);
    }

    inline float evaluateHopalong(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return hopalong(c, maxIter);
    }

    inline float evaluateApollonian(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return apollonian_gasket(c, maxIter);
    }

    inline float evaluateKleinian(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return kleinian(c, maxIter);
    }

    inline float evaluateNewton(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return newton(c, maxIter);
    }

    inline float evaluateFractalNoise(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return fractal_noise(c, maxIter);
    }

    inline float evaluateWorley(DVec2 c, const FractalParameters& p, int maxIter) {
        (void)p;
        return worley(c, maxIter);
    }

    inline float evaluateMandelbrotSweep(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), std::abs(std::sin(p.time)), 0.0f, 2.0f, false, maxIter);
    }

    inline float evaluateMandelbrotSweep2(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), std::abs(std::sin(p.time)), 0.0f, 2.0f, true, maxIter);
    }

    inline float evaluateMandelbrotSweep3(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), std::abs(std::sin(p.time)), 1.0f, 2.0f, false, maxIter);
    }

    inline float evaluateMandelbrotSweep4(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), 0.0f, std::abs(std::sin(p.time)), 2.0f, false, maxIter);
    }

    inline float evaluateMandelbrotSweep5(DVec2 c, const FractalParameters& p, int maxIter) {
        return mandelbrot(c, DVec2(0.0, 0.0), 1.0f, std::abs(std::sin(p.time)), 2.0f, false, maxIter);
    }

    inline constexpr FractalDescriptor fractalDescriptors[] = {
        {"Mandelbrot", evaluateMandelbrot},
        {"Orbit Trap", evaluateMandelbrotOrbitTrap},
        {"Burning Ship", evaluateBurningShip},
        {"Burning Ship Orbit", evaluateBurningShip},
        {"Tricorn", evaluateTricorn},
        {"Tricorn Orbit", evaluateTricorn},
        {"Julia", evaluateJulia},
        {"Julia Orbit", evaluateJuliaOrbit},
        {"Mandelbrot Baseline", evaluateMandelbrot},
        {"Newton", evaluateNewton},
        {"Multibrot", evaluateMultibrot},
        {"Celtic Mandelbrot", evaluateCeltic},
        {"Orbit Angle", evaluateOrbitAngle},
        {"Box Trap", evaluateBoxTrap},
        {"Ikeda", evaluateIkeda},
        {"Henon", evaluateHenon},
        {"Lissajous", evaluateLissajous},
        {"Lyapunov", evaluateLyapunov},
        {"Collatz", evaluateCollatz},
        {"Biomorph", evaluateBiomorph},
        {"Phoenix", evaluatePhoenix},
        {"Magnet", evaluateMagnet1},
        {"Nova", evaluateNova},
        {"Tetration", evaluateTetration},
        {"Gingerbreadman", evaluateGingerbreadman},
        {"Duffing", evaluateDuffing},
        {"Tinkerbell", evaluateTinkerbell},
        {"Gumowski-Mira", evaluateGumowskiMira},
        {"Peter de Jong", evaluatePeterDeJong},
        {"Clifford", evaluateClifford},
        {"Hopalong", evaluateHopalong},
        {"Apollonian", evaluateApollonian},
        {"Kleinian", evaluateKleinian},
        {"Fractal Noise", evaluateFractalNoise},
        {"Worley", evaluateWorley},
        {"Sweep A", evaluateMandelbrotSweep},
        {"Sweep B", evaluateMandelbrotSweep2},
        {"Sweep C", evaluateMandelbrotSweep3},
        {"Sweep D", evaluateMandelbrotSweep4},
        {"Sweep E", evaluateMandelbrotSweep5},
    };

    inline constexpr std::size_t fractalDescriptorCount = sizeof(fractalDescriptors) / sizeof(fractalDescriptors[0]);
}

#endif // FRACTALS_H
