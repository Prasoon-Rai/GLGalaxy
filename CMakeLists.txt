cmake_minimum_required(VERSION 3.21)
project(GLGalaxy LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

# Use SDL2 if it is already installed (Homebrew, apt, vcpkg, ...).
# If it isn't, download and build it as part of this project.
find_package(SDL2 CONFIG QUIET)
if(NOT SDL2_FOUND)
    message(STATUS "SDL2 not found on this system: downloading it")
    include(FetchContent)
    FetchContent_Declare(SDL2
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG        release-2.30.9
            GIT_SHALLOW    TRUE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SDL2)
endif()

find_package(SDL2_mixer CONFIG QUIET)
if(NOT SDL2_mixer_FOUND)
    message(STATUS "SDL2_mixer not found on this system: downloading it")
    include(FetchContent)
    FetchContent_Declare(SDL2_mixer
            GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
            GIT_TAG        release-2.8.0
            GIT_SHALLOW    TRUE)
    set(SDL2MIXER_VENDORED ON CACHE BOOL "" FORCE)
    set(SDL2MIXER_MP3_DRMP3 ON CACHE BOOL "" FORCE)
    set(SDL2MIXER_FLAC OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_OGG OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_OPUS OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_MOD OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_MIDI OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_WAVPACK OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_SAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SDL2_mixer)
endif()

add_executable(GLGalaxy
        main.cpp
        src/glad.c
        globals.h++
        utils/Point.cpp
        utils/Point.h++
        rendering/PointMesh.cpp
        rendering/PointMesh.h++
        Drawing.cpp
        Drawing.h++
        shaders/handeling/Shader.cpp
        shaders/handeling/Shader.h++
        camera/Camera.h++
)

target_include_directories(GLGalaxy PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}          # the bundled glm/ folder
        ${CMAKE_CURRENT_SOURCE_DIR}/include  # glad and KHR
)

# Where the program loads its shaders from, so no path is hardcoded in the code.
target_compile_definitions(GLGalaxy PRIVATE
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders/"
        MUSIC_DIR="${CMAKE_CURRENT_SOURCE_DIR}/music/")

# SDL2main provides the real entry point on Windows.
if(TARGET SDL2::SDL2main)
    target_link_libraries(GLGalaxy PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(GLGalaxy PRIVATE
        SDL2::SDL2
        SDL2_mixer::SDL2_mixer
        OpenGL::GL
)

# On Windows, copy SDL2.dll next to GLGalaxy.exe so it runs straight away.
if(WIN32)
    add_custom_command(TARGET GLGalaxy POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    $<TARGET_RUNTIME_DLLS:GLGalaxy> $<TARGET_FILE_DIR:GLGalaxy>
            COMMAND_EXPAND_LISTS)
endif()
