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
        count, 4, 35.0f, 0.60, 0.9, 0.08
        )) {}

void DustCloud::Draw(const Shader &shader) const {
    shader.Use();
    Mesh.Draw();
}

GalacticBulge::GalacticBulge(int count)
    : Mesh(GenerateGalacticBulge(count, glm::vec3(0.25f, 0.12, 0.25))) {}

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

Nebula::Nebula(int count)
    : Mesh(GenerateLogarithmicSpiralDisk(count, 4, 35.0f, 0.40f, 0.9f, 0.05f)) {}

void Nebula::Draw(const Shader &shader) const {
    shader.Use();
    Mesh.Draw();
}

H2Region::H2Region(int count)
    : Mesh(GenerateLogarithmicSpiralDisk(count, 4, 35.0f, 0.80f, 0.9f, 0.05f)) {}

void H2Region::Draw(const Shader &shader) const {
    shader.Use();
    Mesh.Draw();
}

// Temp:
// glm::vec3(-1.0f, -0.18f, -1.0f),
// glm::vec3(1.0f, 0.18f, 1.0f)