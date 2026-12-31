cmake_minimum_required(VERSION 4.4)
project(GLGalaxy)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 REQUIRED)

add_executable(GLGalaxy
        main.cpp
        src/glad.c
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
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        /opt/homebrew/include
        /opt/homebrew/include/SDL2
)

target_link_libraries(GLGalaxy PRIVATE
        SDL2::SDL2
        "-framework OpenGL"
)