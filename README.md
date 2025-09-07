# 3D Face Points Visualization 🖼️

Visualize 3D face points using **OpenGL 4.6 Core**, **SDL2**, and **GLM**. Select points and connect them to nearest neighbors.

## 🎮 Controls

- **Arrow Keys**: Rotate camera  
- **W / S**: Zoom in/out  
- **Q / E**: Adjust FOV  
- **TAB**: Select next point  

## 🛠️ Requirements

- C++17+, OpenGL 4.6 Core  
- SDL2, GLM (`sudo apt install libsdl2-dev libglm-dev`)  
- GLAD (`glad.c` provided, header at `include/glad/glad.h`)  

## ⚡ Build & Run

```bash
g++ face_points.cpp glad.c -o FacePoints -Iinclude -lSDL2 -ldl -lGL
./FacePoints
````

## 📝 Notes

* Points and colors are hardcoded
* Lines connect the selected point to its 3 nearest neighbors
* Interactive camera for smooth rotation, zoom, and FOV adjustment
