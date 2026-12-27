#include <iostream>
#include <SDL2/SDL.h>
#include <glad/glad.h>
#include "globals.h++"

#include "BackgroundStarts.h++"
#include "shaders/handeling/Shader.h++"

SDL_Window*     GraphicsApplicationWindow = nullptr;
SDL_GLContext   OpenGLContext = nullptr;

void InitializeProgram() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL2 failed to load" << std::endl;
        exit(1);
    } else { std::cout << "SDL2 loaded sucessfully" << std::endl; }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    GraphicsApplicationWindow = SDL_CreateWindow("GL Galaxy", 0, 0, ScreenWidth, ScreenHeight, SDL_WINDOW_OPENGL);

    if (GraphicsApplicationWindow == nullptr) {
        std::cout << "The graphics application window did not setup." << std::endl;
        exit(1);
    } else { std::cout << "The graphics application window setup was successful" << std::endl; }

    OpenGLContext = SDL_GL_CreateContext(GraphicsApplicationWindow);

    if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
        std::cout << "Glad was not initialized" << std::endl;
        exit(1);
    }
}

void Input() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            std::cout << "Goodbye!" << std::endl;
            Quit = true;
        }
    }
}

void MainLoop(const BackgroundStars& background, const Shader& backgroundShader) {
    glEnable(GL_PROGRAM_POINT_SIZE);
    while (!Quit) {
        Input();

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        background.Draw(backgroundShader);

        SDL_GL_SwapWindow(GraphicsApplicationWindow);
        SDL_Delay(16);
    }
}

int main() {
    InitializeProgram();
    {
        Shader backgroundShader(
            "/Users/prasoonrai/CLionProjects/GLGalaxy/shaders/backgroundVert.glsl",
            "/Users/prasoonrai/CLionProjects/GLGalaxy/shaders/backgroundFrag.glsl"
        );

        BackgroundStars background(backgroundStarCount, backgroundStarMinDistance);

        MainLoop(background, backgroundShader);
    }
    SDL_GL_DeleteContext(OpenGLContext);
    SDL_DestroyWindow(GraphicsApplicationWindow);
    SDL_Quit();

    return 0;
}