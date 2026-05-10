# Image Processing

This project provides a small grayscale image library (PGM/P2), a terminal-based drawing UI, and a test harness.

## Build

```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
```

## Run

Terminal UI:

```bash
./cmake-build-debug/image_processing
```

Tests:

```bash
./cmake-build-debug/image_processing_tests
```

## CLI Commands

- `new <w> <h> [value]`
- `load <path>`
- `save <path>` / `write <path>`
- `generate <path> <w> <h>`
- `display [maxW] [maxH]`
- `set <x> <y> <value>`
- `line <x1> <y1> <x2> <y2> <value>`
- `rect <x> <y> <w> <h> <value>`
- `circle <x> <y> <radius> <value>`
- `help`, `exit`

