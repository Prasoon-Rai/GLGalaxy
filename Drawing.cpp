//
// Created by Prasoon Rai on 27/12/26.
//

#include "Drawing.h++"
#include "utils/Point.h++"

BackgroundStars::BackgroundStars(int count, float minDistance)
    : Mesh(GenerateRandomPointCoordinates(
        count,
        minDistance,
        glm::vec2(-1.0f),
        glm::vec2(1.0f)
    )) {}

void BackgroundStars::Draw(const Shader& shader) const {
    shader.Use();
    Mesh.Draw();
}

DustCloud::DustCloud(int count)
    : Mesh(GenerateLogarithmicSpiralDisk(
        count, 2, 35.0f, 0.60, 0.9, 0.08
        )) {}

void DustCloud::Draw(const Shader &shader) const {
    shader.Use();
    Mesh.Draw();
}

GalacticBulge::GalacticBulge(int count)
    : Mesh(GenerateGalacticBulge(count, 0.3f)) {}

void GalacticBulge::Draw(const Shader &shader) const {
    shader.Use();
    Mesh.Draw();
}

DiskStars::DiskStars(int count)
    : Mesh(GenerateExponentialDisk(count, 0.8, 0.08)) {}

void DiskStars::Draw(const Shader &shader) const {
    shader.Use();
    Mesh.Draw();
}

// Temp:
// glm::vec3(-1.0f, -0.18f, -1.0f),
// glm::vec3(1.0f, 0.18f, 1.0f)