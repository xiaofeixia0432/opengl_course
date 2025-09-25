
#pragma once
#include "core.h"
#include <string>

class Shader {
public:
    Shader(const char* vertexShaderSource, const char* fragmentShaderSource);
    ~Shader();
    GLuint getProgram() const { return m_program; }
    // 开始使用shadeer
    void begin();
    // 结束使用shader
    void end();
    
    void setFloat(const std::string &name, float value) const;
    void setInt(const std::string &name, int value) const;
    void setVector3(const std::string &name, float x, float y, float z) const;
    void setVector3(const std::string &name, const float* value) const;
private:
    GLuint m_program = 0;
    // target :shader program
    // type：COMPILE LINK
    void checkCompileErrors(GLuint target, const std::string& type);
};
