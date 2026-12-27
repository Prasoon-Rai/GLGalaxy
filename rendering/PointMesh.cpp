//
// Created by Prasoon Rai on 27/12/26.
//

#include "PointMesh.h++"

PointMesh::PointMesh(const std::vector<glm::vec2>& points) {
    PointCount = static_cast<GLsizei>(points.size());

    Upload(
        points.data(),
        points.size() * sizeof(glm::vec2),
        sizeof(glm::vec2),
        2
    );
}

PointMesh::PointMesh(const std::vector<glm::vec3>& points) {
    PointCount = static_cast<GLsizei>(points.size());

    Upload(
        points.data(),
        points.size() * sizeof(glm::vec3),
        sizeof(glm::vec3),
        3
    );
}

void PointMesh::Upload(const void* data, GLsizeiptr size,
                       GLsizei stride, GLint components) {
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        0, components, GL_FLOAT, GL_FALSE,
        stride, nullptr
    );

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void PointMesh::Draw() const {
    glBindVertexArray(VAO);
    glDrawArrays(GL_POINTS, 0, PointCount);
    glBindVertexArray(0);
}

PointMesh::~PointMesh() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}