# Hyperbox 🧊
### Simulating 4D Kinematics in the Terminal using Pure C

![Language](https://img.shields.io/badge/language-C99-00599C?style=flat-square)
![Coverage](https://img.shields.io/badge/coverage-Enabled-green?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Fedora-blue?style=flat-square)

**Hyperbox** is a lightweight, zero-dependency physics simulation engine designed to run in a standard Linux terminal. It simulates particle kinematics in 4-dimensional space and renders the output using a custom ASCII rasterization pipeline.

---
## 📹 Demo

[![asciicast](https://asciinema.org/a/762017.svg)](https://asciinema.org/a/762017)

#### *(Offline? Run `asciinema play assets/demo.cast` to view locally)*
---
## 🚀 Features

* **4D Simulation:** Simulates physics in 4 spatial dimensions ($X, Y, Z, W$).
* **Terminal Rasterizer:** Custom rendering engine using ASCII characters for depth perception.
* **Chromatic 4th Dimension:** Visualizes the $W$-axis using ANSI color codes.
* **Code Coverage:** Built-in support for GCC's `gcov` analysis.

---

## 🛠️ Installation & Usage

### Build the Project
```bash
make
````

### Run the Simulation

```bash
# Usage: ./hyperbox [e] [vx] [vy] [vz] [vw]
./hyperbox 0.9 2.0 -1.5 0.5 -0.2
```

-----

## 📊 Code Coverage Analysis

This project is compiled with `gcov` instrumentation enabled by default. To analyze which parts of the physics engine are executing:

1.  **Run the Simulation:**
    Start the engine and let it run for a few seconds to exercise the physics loop.
    ```bash
    ./hyperbox
    ```
2.  **Stop the Simulation:**
    Press `Ctrl + C` to exit gracefully. (This flushes the coverage data to disk).
3.  **Generate Report:**
    ```bash
    gcov hyperbox.c
    ```
4.  **View Results:**
    Open `hyperbox.c.gcov` to see line-by-line execution counts.

-----

## 📂 Project Structure

| File | Description |
| :--- | :--- |
| **`hyperbox.c`** | Main 4D engine with coverage instrumentation. |
| **`ball.c`** | 3D predecessor (Reference implementation). |
| **`box.c`** | Legacy prototype. |
| **`Makefile`** | Build automation. |

-----