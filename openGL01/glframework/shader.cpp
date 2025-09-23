#include "shader.h"
#include "checkError.h"
#include <iostream>
#include <fstream>
#include <sstream>
Shader::Shader(const char* vertexShaderSource, const char* fragmentShaderSource)
{
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    // 保证ifstream对象可以抛出异常：
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        // 打开文件
        vShaderFile.open(vertexShaderSource);
        fShaderFile.open(fragmentShaderSource);
        std::stringstream vShaderStream, fShaderStream;
        // 读取文件的缓冲内容到数据流中
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        // 关闭文件处理器
        vShaderFile.close();
        fShaderFile.close();
        // 转换数据流到string
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " << e.what() << std::endl;
    }
    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();
    // createProgram(vShaderCode, fShaderCode);

    // 编译顶点着色器
    GLuint vertexShader =  0;
    GL_CALL(vertexShader = glCreateShader(GL_VERTEX_SHADER));
    GL_CALL(glShaderSource(vertexShader, 1, &vShaderCode, NULL));
    GL_CALL(glCompileShader(vertexShader));
    // 检查编译错误
    int success;
    char infoLog[1024]={'\0'};
    GL_CALL(glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success));
    if (!success) {
        GL_CALL(glGetShaderInfoLog(vertexShader, 1024, NULL, infoLog));
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // 编译片段着色器
    GLuint fragmentShader   =  0;
    GL_CALL(fragmentShader = glCreateShader(GL_FRAGMENT_SHADER));
    GL_CALL(glShaderSource(fragmentShader, 1, &fShaderCode, NULL));
    GL_CALL(glCompileShader(fragmentShader));
    // 检查编译错误
    GL_CALL(glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success));
    if (!success) {
        GL_CALL(glGetShaderInfoLog(fragmentShader, 1024, NULL, infoLog));
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // 链接着色器程序
    m_program =  0;
    GL_CALL(m_program = glCreateProgram());
    GL_CALL(glAttachShader(m_program, vertexShader));
    GL_CALL(glAttachShader(m_program, fragmentShader));
    GL_CALL(glLinkProgram(m_program));
    // 检查链接错误
    GL_CALL(glGetProgramiv(m_program, GL_LINK_STATUS, &success));
    if (!success) {
        GL_CALL(glGetProgramInfoLog(m_program, 1024, NULL, infoLog));
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    // 删除着色器对象
    GL_CALL(glDeleteShader(vertexShader));
    GL_CALL(glDeleteShader(fragmentShader));
    // // 使用着色器程序
    // GL_CALL(glUseProgram(m_program));
}

Shader::~Shader()
{
}

void Shader::begin()
{
    GL_CALL(glUseProgram(m_program));
}

void Shader::end()
{
    GL_CALL(glUseProgram(0));
}
