# Fractal Explorer

A powerful, interactive CPU-based fractal and dynamical systems explorer for macOS. Fully native, no GPU acceleration required - runs on pure CPU for maximum compatibility.

## Features

- **46+ Fractal & Chaotic Systems**: Mandelbrot, Julia sets, Newton's method, Lyapunov exponents, strange attractors, and many more
- **Multiple Color Palettes**: 12 perceptually uniform colormaps (Viridis, Plasma, Magma, etc.)
- **5 Scaling Modes**: Linear, Power, Logarithmic, Exponential, and Square Root
- **Real-time Exploration**: Smooth zooming, panning, and iteration count adjustment
- **Time-varying Fractals**: Animated parameter variations synchronized to elapsed time
- **Pure CPU Rendering**: No GPU/Vulkan dependencies - runs anywhere
- **Cross-platform**: macOS native, built on SDL2

## System Requirements

- **macOS 10.12+** (Sierra or later)
- **CMake 3.10+**
- **SDL2 development libraries**
- **C++17 compatible compiler** (included with Xcode)

## Installation & Building

### Prerequisites

1. **Install Homebrew** (if not already installed):
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

2. **Install Dependencies**:
   ```bash
   brew install cmake sdl2
   ```

### Build Instructions

1. **Clone/Navigate to the project directory**:
   ```bash
   cd /path/to/FractalExplorer
   ```

2. **Create build directory**:
   ```bash
   mkdir build
   cd build
   ```

3. **Configure and build**:
   ```bash
   cmake ..
   make -j4
   ```

4. **Run the application**:
   ```bash
   ./FractalExplorer
   ```

## Controls

### Navigation
- **Mouse Wheel**: Zoom in/out (zooms toward cursor position)
- **F11**: Toggle fullscreen mode
- **Home**: Reset view to default (zoom=1.5, center=-0.75+0i)
- **Escape**: Quit application

### Fractal Selection
- **Left Arrow**: Previous fractal/function
- **Right Arrow**: Next fractal/function

### Colormaps
- **Up Arrow**: Next color palette
- **Down Arrow**: Previous color palette

### Scaling Modes
- **Page Up**: Next scaling function
- **Page Down**: Previous scaling function

### Iteration Control
- **Minus (-)**: Decrease max iterations (minimum: 1)
- **Plus/Equals (=)**: Increase max iterations
- **Comma (,)**: Decrease color scaling factor
- **Period (.)**: Increase color scaling factor

### Playback
- **Space**: Pause/Resume time (for animated functions)

## Available Fractals (46 total)

### Classic Fractals
0. Mandelbrot Set
1. Mandelbrot Orbit Trap
2. Burning Ship
3. Burning Ship Orbit Trap
4. Tricorn (Anti-Mandelbrot)
5. Tricorn Orbit Trap

### Julia Sets
6. Julia Set (c=0.355+0.355i)
7. Julia Orbit Trap (c=0.355+0.355i)
8. Julia Set (c=-0.70176-0.3842i)

### Extended Mandelbrot
9. Mandelbrot (Baseline)
10. Newton's Method
11. Multibrot (z→z^5+c)
12. Celtic Mandelbrot
13. Orbit Angle Coloring
14. Box Trap
15. Ikeda Map

### Chaotic Attractors
16. Hénon Map
17. Lissajous Curve
18. Lyapunov Exponent
19. Collatz Fractal
20. Biomorph
21. Phoenix Fractal
22. Magnet Type 1
23. Nova Fractal
24. Tetration
25. Gingerbreadman Map
26. Duffing Oscillator
27. Tinkerbell Map
28. Gumowski-Mira
29. Peter de Jong Attractor
30. Clifford Attractor
31. Hopalong Attractor
32. Apollonian Gasket
33. Kleinian Group
34. Fractal Brownian Motion
35. Worley Noise

### Animated Fractals (time-varying)
36-45. Dynamic variations of Mandelbrot with sinusoidal parameter changes

## Color Palettes (12 total)

0. **Grayscale** - Simple black to white gradient
1. **Custom Gradient** - Carefully tuned multi-segment gradient
2. **HSV** - Full HSV spectrum gradient (continuous)
3. **Trigonometric** - Cosine-based smooth transitions
4. **Viridis** - Perceptually uniform, colorblind-friendly
5. **Plasma** - High-contrast vibrancy
6. **Magma** - Dark to bright progression
7. **Hot** - Thermal coloring (black→red→yellow→white)
8. **Coolwarm** - Diverging blue-to-red gradient
9. **Twilight** - Cyclic purple-to-orange gradient
10. **Binary** - Pure black and white
11. **Histogram Equalized** - Square root scaling

## Scaling Functions (5 total)

0. **Linear** - Direct mapping (v ∈ [0,1] → [0,1])
1. **Power** - v^scale (adjust with comma/period)
2. **Logarithmic** - log scaling with parameter
3. **Exponential** - Exponential scaling with parameter
4. **Square Root** - v^0.5 (emphasized midtones)

## Performance Tips

### For Smooth Real-time Exploration
- Start with lower iteration counts (64-128)
- Use faster scaling functions (Linear, Power, Sqrt)
- Consider fullscreen mode to eliminate GUI overhead

### For High-quality Renders
- Increase iteration count (512+)
- Use slower zoom/pan operations
- Some fractals render faster than others:
  - Fast: Mandelbrot, Julia, Burning Ship
  - Medium: Chaotic attractors, Newton's method
  - Slow: Lyapunov exponents, Kleinian groups

### Optimization
- The application automatically uses all available CPU cores
- On Mac, compile with optimization: `cmake -DCMAKE_BUILD_TYPE=Release ..`
- Reduce window size temporarily for zoomed-in high-detail regions

## Mathematical Details

### Mandelbrot Set
- Classic iteration: z_{n+1} = z_n^2 + c, starting with z_0 = 0
- Escape radius: 2.0
- Smooth coloring using continuous iteration count

### Julia Sets
- Same iteration, but fixed c parameter
- Boundary structure reveals the behavior of Mandelbrot for that c

### Chaotic Maps
- Iterated 2D difference equations visualized on the plane
- Lyapunov exponent: Measures sensitivity to initial conditions
- Color shows rate of divergence/convergence

### Orbit Traps
- Colors based on minimum distance to a geometric shape
- Reveals intricate orbital dynamics

## Troubleshooting

### "SDL2 not found"
```bash
brew install sdl2
# Then retry: cmake ..
```

### Slow Performance
- Try lower resolution temporarily by resizing window
- Reduce iteration count (use minus key)
- Switch to faster fractals (lower function index)

### Building Issues
- Ensure Xcode Command Line Tools are installed:
  ```bash
  xcode-select --install
  ```
- Clean build: `rm -rf build && mkdir build && cd build && cmake .. && make`

### Crashes on macOS
- Update macOS to latest version
- Reinstall SDL2: `brew uninstall sdl2 && brew install sdl2`

## Development

### Project Structure
```
FractalExplorer/
├── CMakeLists.txt          # Build configuration
├── src/
│   ├── main.cpp            # Application entry point & event loop
│   ├── renderer.h/cpp       # CPU rendering engine
│   ├── fractals.h/cpp       # Fractal calculation functions
│   ├── colormaps.h/cpp      # Color mapping functions
│   └── ...
└── README.md               # This file
```

### Adding New Fractals

1. Add function signature to `fractals.h`:
   ```cpp
   float myNewFractal(DVec2 c, int maxIter);
   ```

2. Implement in `fractals.cpp`:
   ```cpp
   float myNewFractal(DVec2 c, int maxIter) {
       DVec2 z(0, 0);
       for (int i = 0; i < maxIter; i++) {
           // Your iteration here
           if (z.length2() > 16.0) return float(i) / maxIter;
       }
       return 0.0f;
   }
   ```

3. Add to switch statement in `renderer.cpp`:
   ```cpp
   case 46: return Fractals::myNewFractal(c, maxIter);
   ```

4. Rebuild and test!

## History & Credits

Originally a Vulkan GPU-based shader explorer, this version has been refactored to:
- Run entirely on CPU for maximum compatibility
- Support native macOS without GPU requirements
- Retain all mathematical functions and visual quality
- Provide an improved, more responsive user interface

## License

This project is provided as-is for educational and artistic exploration of fractal geometry and dynamical systems.

## Further Learning

- **Fractals**: https://en.wikipedia.org/wiki/Mandelbrot_set
- **Chaos Theory**: https://en.wikipedia.org/wiki/Lyapunov_exponent
- **Strange Attractors**: https://en.wikipedia.org/wiki/Attractor
- **Color Science**: https://viridis.matplotlib.org/

Enjoy exploring the infinite complexity of fractal geometry!
