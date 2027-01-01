//
// Created by Prasoon Rai on 27/12/26.
//

#ifndef GLGALAXY_DRAWING_H
#define GLGALAXY_DRAWING_H

#include "rendering/PointMesh.h++"
#include "shaders/handeling/Shader.h++"

class BackgroundStars {
public:
    BackgroundStars(int count, float minDistance);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};

class DustCloud {
public:
    DustCloud(int count);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};

class GalacticBulge {
public:
    GalacticBulge(int count);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};

class DiskStars {
public:
    DiskStars(int count);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};

class Nebula {
public:
    Nebula(int count);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};

class H2Region {
public:
    H2Region(int count);

    void Draw(const Shader& shader) const;

private:
    PointMesh Mesh;
};
#endif //GLGALAXY_DRAWING_H