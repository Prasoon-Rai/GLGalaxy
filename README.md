# GL Galaxy

## Aim

My main goal with this project is to learn OpenGL.

I will be aiming to create a simple 3D galaxy simulation using OpenGL and C++. The project will involve rendering stars, planets, and other celestial objects, as well as implementing basic physics for their movement.

## Building

You need CMake 3.21 or newer, a C++20 compiler.

```bash
git clone https://github.com/Prasoon-Rai/glGalaxy.git
cd GLGalaxy
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Then run it:

- **macOS / Linux:** `./build/GLGalaxy`
- **Windows:** `build\Release\GLGalaxy.exe`

On Linux, install SDL2 and OpenGL headers first, e.g. `sudo apt install libsdl2-dev libgl1-mesa-dev`.
Shaders are loaded from the `shaders/` folder of the cloned repo, so keep the repo where you built it.s


## Progress

### Day 1 (26/12/2026):

1) Set up the project structure and initialized OpenGL context using SDL2. Implemented basic window creation and event handling.

2) Made a new ___GenerateRandomPointCoordinates___ function which generates random 2 dimension vectors to help draw background stars.

### Day 2 (27/12/2026):

1) Made a new ___PointMesh___ class with associated functions to create a mesh of points to represent stars and other  objects in the galaxy. Implemented basic rendering of the point mesh using OpenGL.

2) Made a new ___BackgroundStars___ class which uses the ___PointMesh___ class to create a background of stars for the galaxy simulation. Implemented basic rendering of the background stars using OpenGL.

3) Made a new ___Shader___ class which handles the loading, compiling, and linking of vertex and fragment shaders. Implemented basic shader functionality for rendering the point mesh and background stars.

Now upon running the program we can see a sky full of background stars:

<img width="631" height="511" alt="Screenshot 2026-12-27 at 4 49 24 PM" src="https://github.com/user-attachments/assets/17ce0e53-739d-4d8f-be5d-24566ac34046" />

### Day 3 (31/12/2026):

1) Added third person free roaming camera functionality, with the help of _Camera.h++_ from LearnOpenGL.com. The camera can be controlled using the WASD keys for movement and the mouse for looking around.

2) Added a new ___GenerateRandom3DPoints___ function to generate random 3D points for the dust particles.

3) Added a new ___DustCloud___ class which uses the ___PointMesh___ class to create a mesh of dust particles in the galaxy simulation. Implemented basic rendering of the dust particles using OpenGL.

Now this is what the simulation looks with random dust particles in a 3D space:
<img width="640" height="510" alt="Screenshot 2026-12-31 at 1 29 18 AM" src="https://github.com/user-attachments/assets/941fadd0-a2dc-4bbc-b9ee-ed9fc815f4a5" />

4) Added a new ___GenerateRandom3DPointsInCircle___ function which takes in the X, Y, Z coordinates inside which we want to generate random points.

Now upon using the _GenerateRandom3DPointsInCircle_ function to render the points, we get the following visual (I also changed the color of the points to RED and also shrank each point's size):

<img width="2518" height="1491" alt="Screenshot 2026-12-31 at 3 11 50 AM" src="https://github.com/user-attachments/assets/fd7fd716-2b07-4606-8297-803ff2c8d0c1" />

### Day 4 (1/1/27):

1) Added a new ___GenerateExponentialDisk___ function which generates points based on exponential disk density.

2) Sent the current time from _main.c++_ to _dustVert.glsl_ in order to calculate the rotation of each dust particle. 

Now here's what the simulation looks like at this stage:

<img width="800" height="471" alt="ScreenRecording2026-12-31at7 45 36PM-ezgif com-optimize" src="https://github.com/user-attachments/assets/91e90b1d-ee2a-4516-8233-428eb1243f8a" />

3) Added a new ___GenerateArchimedeanSpiralDisk___ function which helps generate the dust cloud points in a __Archimedean spiral__.

This is what the dust cloud looks now:

<img width="800" height="471" alt="ScreenRecording2026-12-31at10 15 28PM-ezgif com-optimize" src="https://github.com/user-attachments/assets/136d8734-2ae4-4014-b057-ad9d17ba8911" />

Looks amazing eh? Problem is that Archimedean spiral isn't the most accurate depiction, I will now switch to logarithmic spiral which looks much more realistic!

4) Added a new __GenerateLogarithmicSpiralDisk__ function which now uses the logarithmic spiral to more accurately simulate dust clouds.
   Here's a look of the new simulation of dust clouds:

<img width="800" height="471" alt="ScreenRecording2027-01-01at12 22 55AM-ezgif com-optimize" src="https://github.com/user-attachments/assets/c99eaa95-cbb9-40f7-97d1-563750c217b2" />

5) Added a new ___GenerateGalacticBulge___ function to generate the points for the galactic bulge in center of the galaxy.

This is what the simulations looks like now:

<img width="800" height="471" alt="ScreenRecording2027-01-01at2 00 00AM-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/e262bd92-5271-434f-854c-06f50cee39e8" />

## Day 5 (2/1/27):

1) Added a ___DiskStars___ class to generate a disk of stars around the galaxy which uses the existing ___GenerateExponentialDisk___ function to generate the stars. 

2) Also made each individual particle circular to give it a more natural look.

Here's what the simulation looks like now:
<img width="800" height="471" alt="ScreenRecording2027-01-01at2 40 24PM-ezgif com-optimize" src="https://github.com/user-attachments/assets/3c7ffb3b-b3ac-43ee-bc55-d9af3a407b2f" />

3) Now I implemented __Procedural point sprites__ in the Fragment shader of each object to make each in individual particle circular.
4) I then implemented __Gaussian falloff__ to make the particle softer on the edges.

Heres what it looks like now:

<img width="800" height="471" alt="ScreenRecording2027-01-01at3 12 57PM-ezgif com-optimize" src="https://github.com/user-attachments/assets/dd1cdd8f-f122-4f6b-bc4f-5c33739b2e17" />


5) Next I went on to implement blending which made the scene look significantly better as it now adds the glow from each individual particle.

6) I also gave each particle a random size to make the galaxy more natural with the help of _gl_VertexID_.

Here's the new look of the simulation:

<img width="800" height="471" alt="main" src="https://github.com/user-attachments/assets/4c6fdc3e-219c-4f65-afda-59b00c724b61" />

7) I added 2 more components to the galaxy, the H2 regions and Nebula.

8) I used the ___GenerateLogarithmicSpiralDisk___ function to generate the nebula so that the nebula overlaps the dust arms of the galaxy.
9) I again used the ___GenerateLogarithmicSpiralDisk___ function to generate the H2 regions so that the H2 regions stay on the arms of the galaxy.
10) I also added rotation to the bulge of the galaxy and and changed its shape.

Overall I am pretty satisfied with the way that the galaxy turned
out to be. It looks sooo beautiful now.

Here's a look:

<img width="800" height="471" alt="ScreenRecording2027-01-01at6 45 31PM-ezgif com-optimize" src="https://github.com/user-attachments/assets/523379a0-0f5a-4859-9865-1db0ba559a95" />
