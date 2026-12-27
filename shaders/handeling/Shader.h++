//
// Created by Prasoon Rai on 27/12/26.
//

#ifndef GLGALAXY_SHADER_H
#define GLGALAXY_SHADER_H

#include <glad/glad.h>
#include <string>

class Shader {
public:
    Shader(const std::string& vertexPath,
           const std::string& fragmentPath);

    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void Use() const;

private:
    GLuint ID = 0;

    GLuint CompileShader(GLuint type, const std::string& source);
    GLuint CreateShaderProgram(const std::string& vs, const std::string& fs);
    std::string LoadShaderAsString(const std::string& filename);
};

#endif