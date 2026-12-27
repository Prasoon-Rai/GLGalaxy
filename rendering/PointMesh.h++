//
// Created by Prasoon Rai on 27/12/26.
//

#ifndef GLGALAXY_POINTMESH_H
#define GLGALAXY_POINTMESH_H

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

class PointMesh {
public:
    explicit PointMesh(const std::vector<glm::vec2>& points);
    explicit PointMesh(const std::vector<glm::vec3>& points);

    ~PointMesh();

    PointMesh(const PointMesh&) = delete;
    PointMesh& operator=(const PointMesh&) = delete;

    void Draw() const;

private:
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLsizei PointCount = 0;

    void Upload(const void* data, GLsizeiptr size,
                GLsizei stride, GLint components);
};

#endif //GLGALAXY_POINTMESH_H