# Sand Simulation

A simple falling-sand simulation written in **C++** and rendered with **Raylib**.

The project can be compiled as a native application or compiled to **WebAssembly** using Emscripten and run directly in a web browser.

## Features

- Falling sand simulation
- Interactive sand placement
- C++ implementation
- Raylib rendering
- Native desktop build
- WebAssembly build
- Browser version using JavaScript + WebAssembly

## Project Structure

```text
SandSimulation/
├── include/        # Header files
├── src/            # C++ source files
├── web/             # Web-related files
├── build/           # Generated build files
├── makefile         # Build configuration
├── README.md
└── .gitignore


## Requirements

### Native Build

- **GCC / G++** — C++ compiler
- **GNU Make** — build system
- **Raylib** — graphics library

### Web Build

- **Emscripten** — C++ to WebAssembly compiler
- **GNU Make** — build system

### Runtime

- A modern web browser for the WebAssembly version
