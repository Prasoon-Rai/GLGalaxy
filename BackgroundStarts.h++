//
// Created by Prasoon Rai on 27/12/26.
//

#ifndef GLGALAXY_BACKGROUNDSTARTS_H
#define GLGALAXY_BACKGROUNDSTARTS_H

#include "../Rendering/PointMesh.h++"
#include "../shaders/handeling//Shader.h++"

class BackgroundStars {
public:
    BackgroundStars(int count, float minDistance);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};

#endif //GLGALAXY_BACKGROUNDSTARTS_H