// shader.cpp 实现Shader类，负责加载、编译和链接OpenGL着色器
#include "shader.h"           // Shader类声明
#include "checkError.h"       // OpenGL错误检查工具
#include <iostream>            // 标准输入输出流
#include <fstream>             // 文件流，用于读取着色器源码
#include <sstream>             // 字符串流，用于拼接源码
// 构造函数：加载、编译和链接顶点与片段着色器
Shader::Shader(const char* vertexShaderSource, const char* fragmentShaderSource)
{
    // 用于存储着色器源码
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    // 设置文件流抛出异常，便于捕获读取错误
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        // 打开顶点和片段着色器源码文件
        vShaderFile.open(vertexShaderSource);
        fShaderFile.open(fragmentShaderSource);
        std::stringstream vShaderStream, fShaderStream;
        // 读取文件内容到字符串流
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        // 关闭文件
        vShaderFile.close();
        fShaderFile.close();
        // 转为std::string
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " << e.what() << std::endl;
    }
    // 转为C字符串指针
    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    // 编译顶点着色器
    GLuint vertexShader =  0;
    GL_CALL(vertexShader = glCreateShader(GL_VERTEX_SHADER)); // 创建着色器对象
    GL_CALL(glShaderSource(vertexShader, 1, &vShaderCode, NULL)); // 传入源码
    GL_CALL(glCompileShader(vertexShader)); // 编译
    checkCompileErrors(vertexShader, "COMPILE"); // 检查编译错误

    // 编译片段着色器
    GLuint fragmentShader   =  0;
    GL_CALL(fragmentShader = glCreateShader(GL_FRAGMENT_SHADER));
    GL_CALL(glShaderSource(fragmentShader, 1, &fShaderCode, NULL));
    GL_CALL(glCompileShader(fragmentShader));
    checkCompileErrors(fragmentShader, "COMPILE");

    // 创建并链接着色器程序
    m_program =  0;
    GL_CALL(m_program = glCreateProgram());
    GL_CALL(glAttachShader(m_program, vertexShader));
    GL_CALL(glAttachShader(m_program, fragmentShader));
    GL_CALL(glLinkProgram(m_program));
    // 检查链接错误
    checkCompileErrors(m_program, "LINK");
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

void Shader::setFloat(const std::string &name, float value) const
{
    GL_CALL(glUniform1f(glGetUniformLocation(m_program, name.c_str()), value));
}

void Shader::setInt(const std::string &name, int value) const
{
    GL_CALL(glUniform1i(glGetUniformLocation(m_program, name.c_str()), value));
}

void Shader::setVector3(const std::string &name, float x, float y, float z) const
{
    GL_CALL(glUniform3f(glGetUniformLocation(m_program, name.c_str()), x, y, z));
}

void Shader::setVector3(const std::string &name, const float *value) const
{
    GL_CALL(glUniform3fv(glGetUniformLocation(m_program, name.c_str()), 1, value));
}

void Shader::checkCompileErrors(GLuint target, const std::string &type)
{
    int success;
    char infoLog[1024]={'\0'};
    if(type=="COMPILE"){

        GL_CALL(glGetShaderiv(target, GL_COMPILE_STATUS, &success));
        if (!success) {
            GL_CALL(glGetShaderInfoLog(target, 1024, NULL, infoLog));
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    } else if(type=="LINK"){
        GL_CALL(glGetProgramiv(target, GL_LINK_STATUS, &success));
        if (!success) {
            GL_CALL(glGetProgramInfoLog(target, 1024, NULL, infoLog));
            std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        }   
    }
}
