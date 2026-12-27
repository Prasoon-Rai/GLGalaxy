//
// Created by Prasoon Rai on 27/12/26.
//

#include "BackgroundStarts.h++"
#include "../Utils/Drawing.h++"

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