# Agent Instructions for Aquarium ECS Project

## Build Commands
- Setup build: `./build.sh` (configures CMake)
- Build project: `cd build && make`
- Run executable: `cd build && ./aquarium`
- Clean build: `rm -rf build`

## Lint Commands
- Format code: `clang-format -i src/**/*.c include/**/*.h`
- Lint code: `clang-tidy src/**/*.c -- -Iinclude`

## Test Commands
No automated tests configured. Manual testing by running the executable.

## Code Style Guidelines

### Language & Standards
- Use C11 standard
- Include guards: `#pragma once` in headers
- Standard library: `<stdint.h>`, `<stdbool.h>`, `<stdlib.h>`, `<string.h>`

### Naming Conventions
- Functions: `snake_case` (e.g., `world_init`, `movement_system`)
- Types/Structs: `PascalCase` (e.g., `World`, `GameState`)
- Variables: `snake_case` (e.g., `next_index`, `free_count`)
- Constants: `UPPER_SNAKE_CASE` (e.g., `MAX_ENTITIES`)

### Imports & Includes
- Local headers: `"relative/path/header.h"`
- System headers: `<system_header.h>`
- Group includes: system first, then local
- Use relative paths from project root

### Error Handling
- Minimal error checking; assume operations succeed
- Use `assert()` for debug builds if needed
- Return early on failure when appropriate

### Code Structure
- ECS architecture with systems operating on components
- Function parameters: pointers for output, const pointers for input
- Use `u32` and `f32` typedefs for clarity
- Keep functions small and focused</content>
<parameter name="filePath">/home/logan/dev/aquarium/AGENTS.md