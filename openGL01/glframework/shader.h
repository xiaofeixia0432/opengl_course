#pragma once
#include "core.h"

class Shader {
public:
    Shader(const char* vertexShaderSource, const char* fragmentShaderSource);
    ~Shader();
    void createProgram(const char* vertexShaderSource, const char* fragmentShaderSource);
    void use() const;
    GLuint getProgram() const { return m_program; }
    // 开始使用shadeer
    void begin();
    // 结束使用shader
    void end();
private:
    GLuint m_program = 0;
};
