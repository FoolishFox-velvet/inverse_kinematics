# Inverse Kinematics Limb & Target Pursuit Simulation

---

## Features

- **Multi-Segment IK Limb:** A `12`-segment articulated limb anchored at the bottom center (`1500x900` window) that rotates toward the active target using angular delta updates.
- **Autonomous Target Spawning:** Up to `100` targets spawn and wrap around screen boundaries with randomized jitter.
- **Bias & Escape Steering:** Targets react to root/boundary bias zones and apply an evasive push when inside the limb tip's detection radius (`100px`).
- **Dynamic Visualization & Debug Overlay:** Color interpolation shifts continuously over time, with an optional debug overlay showing bias rectangles and the end-effector range circle.

---

## Controls

| Input | Action |
| :--- | :--- |
| **D** | Toggle debug bias rectangles and end-effector range circle |
| **Up / Down Arrow** | Increase / decrease `escape_factor` |
| **Esc / Close Window** | Exit simulation |

---

## Requirements

- **C++ Compiler:** Supporting C++11 or later (`constexpr`, `auto`, range-based loops).
- **Raylib:** Installed and linked in your development environment (including `rlgl.h` and `raymath.h`).

---

## Building and Running

Compile the code and link it against Raylib. For example, using `g++` on Linux:

```bash
g++ main.cpp -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o ik_sim
./ik_sim
