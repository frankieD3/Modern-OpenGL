#pragma once

#include <fstream>
#include <iostream>
#include <stdio.h>

#include "GL/glew.h"

extern GLuint shader;
extern const char *vShader;
extern const char *fShader;

class Shader
{
public:
    Shader();

    ~Shader();

    void CreateFromFiles(const char *vertexPath,
                         const char *fragmentPath);

    void CreateFromString(const char *vertexCode,
                          const char *fragmentCode);

    std::string ReadFile(const char *filePath);

    GLuint GetProjectionLocation();

    GLuint GetModelLocation();

    GLuint      GetViewLocation();

    void UseShader();

    void ClearShader();

private:
    GLuint shaderID;

    GLuint uniformModel;

    GLuint uniformProjection;

    GLuint uniformView;

    void CompileShader(const char *vertexCode,
                        const char *fragmentCode);

    void AddShader(GLuint program,
                   const char *shaderCode,
                   GLenum shaderType);
};
