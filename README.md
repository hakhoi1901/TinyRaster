# SoftRaster3D

A from-scratch 3D to 2D software renderer written in C++ using the Windows API (GDI) for displaying the framebuffer. This project demonstrates the core concepts of the 3D graphics pipeline without relying on hardware acceleration like OpenGL or DirectX.

## Features

- **Software Rasterization:** Custom implementation of drawing lines and rasterizing triangles directly to a pixel buffer.
- **3D Mathematics:** Custom vector and matrix operations including View and Perspective Projection matrices.
- **Camera System:** First-person camera with keyboard (movement) and mouse (look around) controls.
- **Model Loading:** Parses and loads 3D geometry (vertices, edges, faces) from text files.
- **Model Generator:** Included utility to procedurally generate 3D shapes (Cube, Pyramid, Sphere, Grid).
- **Clipping & Culling:** Basic Z-clipping and Z-culling to prevent drawing objects behind the camera.

## Building the Project

Make sure you have `g++` (MinGW) installed.

### 1. Build the Renderer (`main.exe`)
Run the following command in PowerShell or Command Prompt from the project root:
```powershell
g++ main.cpp math_3d.cpp model_loader.cpp graphics_pipeline.cpp -o main.exe -lgdi32
```

### 2. Build the Model Generator (`generate.exe`)
Move into the `model` folder and compile the generator:
```powershell
cd model
g++ generate.cpp -o generate.exe
cd ..
```

---

## Usage

### Generating Models

The `generate.exe` utility allows you to create 3D shape files which the renderer can display. 
**Syntax:** `.\generate.exe <output_file> <shape_name> [parameters...]`

**Available Shapes:**
*   **Cube:** `cube <x> <y> <z> <size>`
    ```powershell
    .\model\generate.exe model\my_cube.txt cube 0 0 5 2
    ```
*   **Pyramid:** `pyramid <x> <y> <z> <size> <height>`
    ```powershell
    .\model\generate.exe model\my_pyramid.txt pyramid -2 0 3 2 3
    ```
*   **Flat Oxy Grid:** `flat_oxy <range> <step> <y_level>`
    ```powershell
    .\model\generate.exe model\my_grid.txt flat_oxy 10 1.0 -2.0
    ```
*   **Sphere:** `sphere <x> <y> <z> <radius> <segments> <rings>`
    ```powershell
    .\model\generate.exe model\my_sphere.txt sphere 2 2 5 1.0 16 16
    ```

### Running the Renderer

After generating a model or using an existing one, pass its path to the renderer:

```powershell
.\main.exe model\my_cube.txt
```
*(If you run `.\main.exe` without parameters, it will attempt to open `model.txt` in the root folder).*

### Controls

- `W`, `A`, `S`, `D`: Move camera (Forward, Left, Backward, Right)
- `Space`: Move Up
- `Left Shift`: Move Down
- `Mouse`: Look around (Yaw and Pitch)
- `Arrow Keys`: Alternative camera rotation
- `Esc`: Exit application