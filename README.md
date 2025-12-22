# Aquarium ECS Project Overview

## Introduction

The Aquarium ECS project is a 3D simulation of an underwater aquarium built using an Entity-Component-System (ECS) architecture in C. It leverages Raylib for graphics and input handling. The simulation features fish that swim, behave autonomously, and interact within a bounded tank environment. The project emphasizes clean, modular code with a focus on performance, extensibility, and clear documentation explaining the rationale behind design decisions in the ECS framework.

Key features:
- ECS architecture for scalable entity management
- Real-time 3D rendering with lighting
- Autonomous fish behavior and movement
- Collision avoidance and boundary enforcement
- Configurable fish types via CSV-like files
- Support for props (currently disabled)

## Architecture

The project uses ECS to separate data (components) from logic (systems). Entities are simple IDs, components are pure data structs, and systems operate on groups of components.

### Core Modules
- **ECS**: Entity management, component storage (sparse sets), and system updates.
- **Game**: Game context, spawning, fish/prop types.
- **Systems**: Update loops for movement, behavior, animation, rendering, lighting.
- **Core**: Assets management, constants.
- **Main**: Entry point, input handling, rendering loop.

### Data Flow
1. Initialization: Load assets, fish types, set up ECS world and game state.
2. Main Loop: Update systems (animation → behavior → movement), handle input, render.
3. Rendering: Use Raylib to draw 3D models with lighting.

## Components

Components are data attached to entities. Stored in sparse sets for efficient access.

- **Position**: `Vector3 pos` - World coordinates.
- **Velocity**: `Vector3 vel` - Movement vector (units per second).
- **Rotation**: `float yaw, pitch` - Orientation in radians.
- **Fish**: `int type_id, FishState state, float state_timer, Vector3 target_dir` - Fish-specific data (type, behavior state, timer, direction).
- **AnimationData**: `int anim_index, float current_time` - For animated models.
- **RenderModel**: `int16_t model_id, float scale` - Rendering info.

## Systems

Systems process components in update loops.

### Movement System
Handles physics: velocity integration, collision resolution, boundary clamping.

**Math Overview**:
- **Integration**: `pos += vel * dt` (dt = frame time).
- **Boundaries**: Clamp pos to tank limits (-25 to 25 x, 0 to 20 y, -12.5 to 12.5 z).
- **Collisions**: Spatial grid (GRID_X/Y/Z cells) for O(n) checks.
  - Populate grid with entities having Position.
  - Resolve within cells and adjacent cells using sphere overlap.
  - Separation: `diff = pos1 - pos2`, `dist = length(diff)`, if `dist < min_dist`, push apart by `overlap * factor`.

### Behavior System
Controls fish AI: state transitions, target selection, steering.

**Math Overview**:
- **States**: IDLE (hover), SWIMMING (move to target).
- **Target Selection**: Find nearest entity (fish or prop) within `max_dist`, excluding self.
- **Steering**: Rotate towards `target_dir` using yaw/pitch updates.
- **Timers**: Switch states after random `wander_time`.
- **Wander**: Random direction within `wander_radius`.

### Animation System
Advances model animations based on time.

- Increment `current_time += dt` for entities with AnimationData.
- Loop animations as needed.

### Render System
Draws the scene using Raylib.

- Camera setup (perspective, positioned above tank).
- Render models with transforms (pos, rot, scale).
- Lighting applied via shaders.

### Lighting System
Prepares lighting data (currently basic, can be extended).

## Build and Run

### Prerequisites
- C11 compiler (e.g., GCC/Clang)
- CMake
- Raylib library

### Commands
```bash
# Setup
./build.sh  # Configures CMake

# Build
cd build && make

# Run
cd build && ./aquarium
```

### Controls
- **F1**: Toggle stats overlay (FPS, entity counts).
- **Mouse**: (Removed) Previously added food; now no click actions.
- **ESC**: Close window.

## Code Style

- **Language**: C11.
- **Naming**: `snake_case` for functions/variables, `PascalCase` for types/structs, `UPPER_SNAKE_CASE` for constants.
- **Headers**: `#pragma once`, relative includes.
- **Error Handling**: Minimal asserts; assume success.
- **Linting**: `clang-format` for formatting, `clang-tidy` for checks.
- **Documentation**: Doxygen-style comments explain the "why" behind functions, structs, and logic in the ECS architecture, focusing on purpose and reasoning rather than implementation details. Logic comments (//) similarly emphasize rationale.

## Assets

- **Models**: GLB files (e.g., `clownfish.glb`) in `assets/`.
- **Shaders**: Lighting GLSL in `assets/shaders/`.
- **Configs**: `fish_types.cfg` (CSV: name, model_path, cost, speed, sell_value, grow_time, wander_time, wander_radius, scale).
- **Props**: `prop_types.cfg` (similar, but spawning disabled).

## Current State

Post-cleanup: Food system removed (no clicking to add food, no food entities). Props and ground loading commented out but code preserved. No automated tests. Project builds and runs; fish swim idly in tank with collision avoidance.

For extensions: Add props by uncommenting spawn code, implement feeding mechanics, or enhance AI with pathfinding.