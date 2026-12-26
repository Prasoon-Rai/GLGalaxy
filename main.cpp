#include <iostream>
#include <SDL2/SDL.h>
#include <glad/glad.h>

int ScreenWidth = 640;
int ScreenHeight = 480;
SDL_Window*     GraphicsApplicationWindow = nullptr;
SDL_GLContext   OpenGLContext = nullptr;
bool Quit = false;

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

    GraphicsApplicationWindow = SDL_CreateWindow("Learn OpenGL", 0, 0, ScreenWidth, ScreenHeight, SDL_WINDOW_OPENGL);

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

void MainLoop() {
    while (!Quit) {
        Input();
        SDL_GL_SwapWindow(GraphicsApplicationWindow);
        SDL_Delay(16);
    }
}

int main() {
    InitializeProgram();
    MainLoop();
}