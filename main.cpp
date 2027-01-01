#include <iostream>
#include <SDL2/SDL.h>
#include <glad/glad.h>
#include "globals.h++"
#include "camera/Camera.h++"
#include <SDL2/SDL_mixer.h>

#include "Drawing.h++"
#include "shaders/handeling/Shader.h++"

SDL_Window*     GraphicsApplicationWindow = nullptr;
SDL_GLContext   OpenGLContext = nullptr;
Mix_Music* BackgroundMusic = nullptr;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

Camera camera(glm::vec3(0.0f, 2.0f, 4.0f));


void InitializeProgram() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL2 failed to load" << std::endl;
        exit(1);
    } else { std::cout << "SDL2 loaded sucessfully" << std::endl; }

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        std::cout << "SDL2 failed to load: " << SDL_GetError() << std::endl;
        exit(1);
    } else { std::cout << "SDL2 loaded successfully" << std::endl; }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cout << "SDL_mixer failed to initialize: " << Mix_GetError() << std::endl;
    } else {
        BackgroundMusic = Mix_LoadMUS(MUSIC_DIR "background_music.mp3");
        if (!BackgroundMusic) {
            std::cout << "Failed to load MP3: " << Mix_GetError() << std::endl;
        } else {
            Mix_PlayMusic(BackgroundMusic, -1);
        }
    }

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
    SDL_SetRelativeMouseMode(SDL_TRUE);
}

void SetMatrices(GLuint program,
                 const glm::mat4& model,
                 const glm::mat4& view,
                 const glm::mat4& perspective) {

    glUniformMatrix4fv(
        glGetUniformLocation(program, "model"),
        1, GL_FALSE, &model[0][0]
    );

    glUniformMatrix4fv(
        glGetUniformLocation(program, "view"),
        1, GL_FALSE, &view[0][0]
    );

    glUniformMatrix4fv(
        glGetUniformLocation(program, "projection"),
        1, GL_FALSE, &perspective[0][0]
    );
}

void Input() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            Quit = true;
        } else if (event.type == SDL_MOUSEMOTION) {
            camera.ProcessMouseMovement(event.motion.xrel, -event.motion.yrel);
        } else if (event.type == SDL_MOUSEWHEEL) {
            camera.ProcessMouseScroll(event.wheel.y);
        } else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
            Quit = true;
        }
    }

    const Uint8* state = SDL_GetKeyboardState(nullptr);
    if (state[SDL_SCANCODE_W]) camera.ProcessKeyboard(FORWARD, deltaTime);
    if (state[SDL_SCANCODE_S]) camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (state[SDL_SCANCODE_A]) camera.ProcessKeyboard(LEFT, deltaTime);
    if (state[SDL_SCANCODE_D]) camera.ProcessKeyboard(RIGHT, deltaTime);
}

void MainLoop(const BackgroundStars& background, const Shader& backgroundShader, const DustCloud& dust, const Shader& dustShader, const GalacticBulge& bulge, const Shader& bulgeShader, const DiskStars& diskstars, const Shader& diskStarShader, const Nebula& nebula, const Shader& NebulaShader, const H2Region& H2Region, const Shader& H2RegionShader) {
    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glDisable(GL_DEPTH_TEST);

    while (!Quit) {

        float currentFrame = SDL_GetTicks() / 1000.0f;
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        Input();

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            (float)ScreenWidth / (float)ScreenHeight,
            0.1f, 100.0f
        );
        glm::mat4 view = camera.GetViewMatrix();

        background.Draw(backgroundShader); // Drawing background stars

        dustShader.Use();
        // Send the current frame over to the vertex shader
        glUniform1f(glGetUniformLocation(dustShader.ID, "currentTime"), currentFrame);
        glUniform1f(glGetUniformLocation(dustShader.ID, "dustcloudrotationSpeed"), dustcloudrotationSpeed);
        SetMatrices(dustShader.ID, model, view, projection);
        dust.Draw(dustShader); // Drawing dust

        bulgeShader.Use();
        glUniform1f(glGetUniformLocation(bulgeShader.ID, "currentTime"), currentFrame);
        glUniform1f(glGetUniformLocation(bulgeShader.ID, "bulgeRotationSpeed"), bulgeRotationSpeed);
        SetMatrices(bulgeShader.ID, model, view, projection);
        bulge.Draw(bulgeShader); // Drawing the galactic bulge

        diskStarShader.Use();
        glUniform1f(glGetUniformLocation(diskStarShader.ID, "currentTime"), currentFrame);
        glUniform1f(glGetUniformLocation(diskStarShader.ID, "diskStarSpeed"), diskStarSpeed);
        SetMatrices(diskStarShader.ID, model, view, projection);
        diskstars.Draw(diskStarShader); // Drawing Disk stars

        NebulaShader.Use();
        glUniform1f(glGetUniformLocation(NebulaShader.ID, "currentTime"), currentFrame);
        glUniform1f(glGetUniformLocation(NebulaShader.ID, "nebulaSpeed"), nebulaSpeed);
        SetMatrices(NebulaShader.ID, model, view, projection);
        nebula.Draw(NebulaShader);

        H2RegionShader.Use();
        glUniform1f(glGetUniformLocation(H2RegionShader.ID, "currentTime"), currentFrame);
        glUniform1f(glGetUniformLocation(H2RegionShader.ID, "h2regionspeed"), h2regionspeed);
        SetMatrices(H2RegionShader.ID, model, view, projection);
        H2Region.Draw(H2RegionShader);

        SDL_GL_SwapWindow(GraphicsApplicationWindow);
    }
}

int main(int argc, char* argv[]) {
    InitializeProgram();
    {
        Shader backgroundShader(
            SHADER_DIR "backgroundVert.glsl",
            SHADER_DIR "backgroundFrag.glsl"
        );

        Shader dustShader(
            SHADER_DIR "dustVert.glsl",
            SHADER_DIR "dustFrag.glsl"
            );

        Shader bulgeShader(
            SHADER_DIR "bulgeVert.glsl",
            SHADER_DIR "bulgeFrag.glsl"
            );

        Shader diskStarShader(
            SHADER_DIR "diskStar.vert",
            SHADER_DIR "diskStar.frag"
            );

        Shader NebulaShader(
            SHADER_DIR "Nebula.vert",
            SHADER_DIR "Nebula.frag"
            );

        Shader H2RegionShader(
            SHADER_DIR "H2Region.vert",
            SHADER_DIR "H2Region.frag"
            );

        BackgroundStars background(backgroundStarCount, backgroundStarMinDistance);
        DustCloud dust(dustCount);
        GalacticBulge bulge(bulgeCount);
        DiskStars diskstars(diskstarsCount);
        Nebula nebula(NebulaCount);
        H2Region H2Region(H2RegionCount);

        MainLoop(background, backgroundShader, dust, dustShader, bulge, bulgeShader, diskstars, diskStarShader, nebula, NebulaShader, H2Region, H2RegionShader);
    }
    Mix_FreeMusic(BackgroundMusic);
    Mix_CloseAudio();
    SDL_GL_DeleteContext(OpenGLContext);
    SDL_DestroyWindow(GraphicsApplicationWindow);
    SDL_Quit();

    return 0;
}