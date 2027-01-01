//
// Created by Prasoon Rai on 27/12/26.
//

#include "Shader.h++"
#include <fstream>
#include <iostream>

GLuint Shader::CompileShader(GLuint type, const std::string& source) {
    GLuint shaderObject = glCreateShader(type);

    const char* src = source.c_str();
    glShaderSource(shaderObject, 1, &src, nullptr);
    glCompileShader(shaderObject);

    return shaderObject;
}

GLuint Shader::CreateShaderProgram(const std::string& vs, const std::string& fs) {
    GLuint programObject = glCreateProgram();

    GLuint myVertexShader = CompileShader(GL_VERTEX_SHADER, vs);
    GLuint myFragmentShader = CompileShader(GL_FRAGMENT_SHADER, fs);

    glAttachShader(programObject, myVertexShader);
    glAttachShader(programObject, myFragmentShader);
    glLinkProgram(programObject);

    glDeleteShader(myVertexShader);
    glDeleteShader(myFragmentShader);

    return programObject;
}

std::string Shader::LoadShaderAsString(const std::string& filename) {
    std::string result = "";

    std::string line = "";
    std::ifstream myFile(filename.c_str());

    if (myFile.is_open()) {
        while (std::getline(myFile, line)) {
            result += line + "\n";
        }
        myFile.close();
    } else {
        std::cerr << "Could not open shader file: " << filename << std::endl;
    }

    return result;
}

Shader::Shader(const std::string& vertexPath,
               const std::string& fragmentPath) {
    std::string vertexSource = LoadShaderAsString(vertexPath);
    std::string fragmentSource = LoadShaderAsString(fragmentPath);

    ID = CreateShaderProgram(vertexSource, fragmentSource);
}

void Shader::Use() const {
    glUseProgram(ID);
}

Shader::~Shader() {
    glDeleteProgram(ID);
}