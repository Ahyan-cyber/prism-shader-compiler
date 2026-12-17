# C++ Bytecode Shader Compiler & Real-Time Rendering Engine

A procedural RGB shader compiler and virtual machine written from scratch in modern C++17. It parses mathematical expressions into an Algebraic Data Type Abstract Syntax Tree (AST), performs compile-time constant folding, compiles the AST into flat stack-based bytecode, and renders live 60 FPS animations via OpenGL texture streaming.

## Architecture & Pipeline

```text
Formula String ("0.5 + 0.5 * sin(x * 20.0 + t)")
       │
       ▼  Lexer (tokenize)
Flat Token Stream
       │
       ▼  Recursive-Descent Parser (precedence: ^ > * / > + -)
AST (std::variant + std::unique_ptr)
       │
       ▼  Constant Folder (bottom-up compile-time evaluation)
Optimized AST
       │
       ▼  Post-Order Bytecode Compiler
Flat Bytecode Instructions + Max Stack Depth
       │
       ├──► Stack Virtual Machine (zero-allocation sp-indexed execution)
       │         ├──► GLFW / OpenGL Streaming Quad (--a: 60 FPS live animation)
       │         └──► Contiguous 1D Framebuffer (--s: static .ppm export)
       └──► Benchmark Suite (--benchmark: AST tree-walk vs. Bytecode VM)

```

## Key Engineering Highlights
* **Algebraic Data Type AST:** Built with `std::variant` and `std::visit` (`overloaded` visitor pattern), eliminating virtual function table overhead while keeping expression nodes type-safe.
* **Domain-Safe Execution:** Epsilon-guarded division (`1e-9`), clamped `sqrt` domains, and finite output checks prevent `NaN`/`Inf` propagation across arbitrary user-typed formulas.
* **Zero-Allocation Stack VM:** Tracks maximum operand stack depth during compilation and pre-allocates a flat `std::vector<double>` once per VM instance.
* **Real-Time GPU Texture Streaming:** Streams a `400×400` CPU-evaluated RGB8 buffer to an OpenGL `GL_TEXTURE_2D` via `glTexSubImage2D` and upscales linearly onto an `800×800` viewport.
* **Transactional Hot-Reload:** Re-compiles custom user formulas from the terminal at runtime while preserving the active shader if a syntax error occurs.

## Project Structure

```text
shader-compiler/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── ast.hpp         # std::variant AST nodes & tree-walk evaluator
│   ├── benchmark.hpp   # High-resolution AST vs. VM benchmark interface
│   ├── compiler.hpp    # Constant folder & post-order bytecode emitter
│   ├── image.hpp       # Contiguous 1D RGB framebuffer & PPM exporter
│   ├── lexer.hpp       # Tokenizer & token definitions
│   ├── parser.hpp      # Recursive-descent expression parser
│   ├── vm.hpp          # Zero-allocation stack virtual machine
│   └── window.hpp      # GLFW window, OpenGL texture & input polling
└── src/
    ├── ast.cpp
    ├── benchmark.cpp
    ├── compiler.cpp
    ├── image.cpp
    ├── lexer.cpp
    ├── main.cpp
    ├── parser.cpp
    ├── vm.cpp
    └── window.cpp
```

## Supported Language Syntax
* **Variables:** `x` (horizontal UV in `[0, 1]`), `y` (vertical UV in `[0, 1]`), `t` (elapsed simulation time in seconds)
* **Operators (by precedence):**
  1. Parentheses: `(...)`
  2. Exponentiation (right-associative): `^`
  3. Unary negation: `-expr`
  4. Multiplication & Division: `*`, `/`
  5. Addition & Subtraction: `+`, `-`
* **Built-in Functions:** `sin(x)`, `cos(x)`, `sqrt(x)`, `abs(x)`

## Performance Benchmarks (`1280×720` | `2.76M` Channel Evaluations, `-O3`)

| Benchmark Workload | AST Tree-Walk | Bytecode VM | Speedup | Max Pixel Diff |
| :--- | :---: | :---: | :---: | :---: |
| **Foldable Constant Sub-Expressions** | 231.91 ms (11.92 MEvals/s) | 110.71 ms (24.97 MEvals/s) | **2.09x** | `0.000e+00` |
| **Pure Dynamic Expressions (No Folding)** | 118.22 ms (23.39 MEvals/s) | 85.31 ms (32.41 MEvals/s) | **1.39x** | `0.000e+00` |

## Build & Run

### Prerequisites (Ubuntu / WSL2)
```bash
sudo apt update && sudo apt install -y cmake g++ libglfw3-dev libgl1-mesa-dev
```

### Build (Release Mode)
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### CLI Modes
```bash
# 1. Live animated OpenGL window (default)
./build/shader_engine --a

# 2. Export static 800x800 PPM image (t = 0.0)
./build/shader_engine --s

# 3. Run 1280x720 AST vs. Bytecode VM benchmark
./build/shader_engine --benchmark

# 4. Pass custom R, G, B channel formulas
./build/shader_engine --a \
  --r "0.5 + 0.5 * sin(x * 20.0 + t * 3.0)" \
  --g "0.5 + 0.5 * cos(y * 20.0 - t * 3.0)" \
  --b "0.5 + 0.5 * sin((x + y) * 15.0)"
```

## Interactive Window Controls (`--a` mode)

| Key | Action |
| :--- | :--- |
| `1` – `4` | Switch between 4 built-in animated shader presets |
| `Space` | Pause / Resume simulation time `t` |
| `R` | Reset simulation time (`t = 0.0`) |
| `H` | Hot-reload custom R, G, B formulas from terminal |
| `Esc` | Close window and exit |