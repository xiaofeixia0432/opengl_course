
#include "glframework/core.h"
#include "wrapper/checkError.h"
#include "application/app.h"
#include "glframework/shader.h"
#include "glframework/texture.h"
#include "application/stb_image.h"

#include <iostream>
using namespace std;

GLuint vao=0;
GLuint shaderProgram=0;
Shader *shader = nullptr;
Texture *texture = nullptr;
Texture *moonTexture = nullptr;
Texture *pandaTexture = nullptr;

// 实现一个响应窗体大小变化的函数 
void frameBufferSizeCallback(GLFWwindow* window, int width, int height)
{ 
    cout << "width:" << width << " height:" << height << endl;
    // 设置新的视口大小
    glViewport(0, 0, width, height);
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    cout<<"key:" << key << " scancode:" << scancode << " action:" << action << " mods:" << mods << endl;
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true); // 设置窗体关闭标志
}


void onResize(int width, int height) {
    cout << "onResize  width:" << width << " onResize  height:" << height << endl;
    // 设置新的视口大小
    GL_CALL(glViewport(0, 0, width, height));
}

void onKey(int key, int scancode, int action, int mods) {
    cout<<"onKey key:" << key << ",onKey scancode:" << scancode << " , onKey action:" << action << " , onKey mods:" << mods << endl;
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        appInstance->getWindow(); // 设置窗体关闭标志
}

void prepare() {

    float vertices[] = {
        // 位置       
        -0.5f, -0.5f, 0.0f, // 左下角
         0.5f, -0.5f, 0.0f, // 右下角
         0.0f,  0.5f, 0.0f  // 顶部
    };
 
    GLuint vbo=0;
    // 创建vbo,但是没有分配显存
    GL_CALL(glGenBuffers(1, &vbo));
    cout<<"vbo:"<<vbo<<endl;
    // 绑定vbo
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, vbo));
    // 分配显存
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW));

    GLuint vao=0;
    GL_CALL(glGenVertexArrays(1, &vao));
    GL_CALL(glBindVertexArray(vao));
    // 启用顶点属性
    GL_CALL(glEnableVertexAttribArray(0));
    // 告诉显卡如何解析显存数据
    GL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0));

    // 解绑vbo
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, 0));
    // 解绑vao
    GL_CALL(glBindVertexArray(0));



}

void prepareSingleBuffer() {
    float vertices[] = {
        // 位置       
        -0.5f, -0.5f, 0.0f, // 左下角
         0.5f, -0.5f, 0.0f, // 右下角
         0.0f,  0.5f, 0.0f  // 顶部
    };
    float colors[] = {
        // 颜色
        1.0f, 0.0f, 0.0f, // 红色
        0.0f, 1.0f, 0.0f, // 绿色
        0.0f, 0.0f, 1.0f  // 蓝色
    };
 
    GLuint posVbo=0, colorVbo=0;
    // 创建vbo,但是没有分配显存
    GL_CALL(glGenBuffers(1, &posVbo));
    GL_CALL(glGenBuffers(1, &colorVbo));
    cout<<"posVbo:"<<posVbo<<",colorVbo:"<<colorVbo<<endl;
    // 绑定位置vbo
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, posVbo));
    // 分配显存
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW));
    
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, colorVbo));
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW));

    GLuint vao=0;
    GL_CALL(glGenVertexArrays(1, &vao));
    GL_CALL(glBindVertexArray(vao));
    // 告诉显卡如何解析显存数据
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, posVbo));
    GL_CALL(glEnableVertexAttribArray(0));
    GL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0));
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, colorVbo));
    GL_CALL(glEnableVertexAttribArray(1));
    GL_CALL(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0));
    GL_CALL(glBindVertexArray(0));

}


void prepareInterleavedBuffer() {
    // 顶点数据: 位置(3) + 颜色(3) + uv(2)
    float vertices[] = {
        // 位置           // 颜色         // uv
        -0.5f, -0.5f, 0.0f,  1,0,0,   0.0f, 0.0f, // 左下
         0.5f, -0.5f, 0.0f,  0,1,0,   1.0f, 0.0f, // 右下
         0.5f,  0.5f, 0.0f,  0,0,1,   1.0f, 1.0f, // 右上
        -0.5f,  0.5f, 0.0f,  1,1,1,   0.0f, 1.0f  // 左上
    };
    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };
    GLuint vbo=0, ebo=0;
    GL_CALL(glGenBuffers(1, &vbo));
    GL_CALL(glGenBuffers(1, &ebo));
    GL_CALL(glGenVertexArrays(1, &vao));
    GL_CALL(glBindVertexArray(vao));
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, vbo));
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW));
    GL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo));
    GL_CALL(glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW));
    // 位置属性
    GL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0));
    GL_CALL(glEnableVertexAttribArray(0));
    // 颜色属性
    GL_CALL(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))));
    GL_CALL(glEnableVertexAttribArray(1));
    // uv属性
    GL_CALL(glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))));
    GL_CALL(glEnableVertexAttribArray(2));
    GL_CALL(glBindVertexArray(0));
}

void prepareShader() {
    shader = new Shader("assets/shaders/vertex.glsl", "assets/shaders/fragment.glsl");
    // const char* vertexShaderSource = R"(
    //     #version 330 core
    //     layout(location = 0) in vec3 aPos;
    //     layout(location = 1) in vec3 aColor;
    //     out vec3 ourColor; // 向片段着色器输出颜色值
    //     void main()
    //     {
    //         gl_Position = vec4(aPos, 1.0);
    //         ourColor = aColor; // 将输入的颜色传递给片段着色器
    //     }
    // )";

    // const char* fragmentShaderSource = R"(
    //     #version 330 core
    //     out vec4 FragColor;
    //     in vec3 ourColor; // 从顶点着色器接收颜色值
    //     void main()
    //     {
    //         FragColor = vec4(ourColor, 1.0); // 使用传入的颜色值
    //     }
    // )";

    // // 编译顶点着色器
    // GLuint vertexShader;
    // GL_CALL(vertexShader = glCreateShader(GL_VERTEX_SHADER));
    // GL_CALL(glShaderSource(vertexShader, 1, &vertexShaderSource, NULL));
    // GL_CALL(glCompileShader(vertexShader));
    // // 检查编译错误
    // int success;
    // char infoLog[1024]={'\0'};
    // GL_CALL(glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success));
    // if (!success) {
    //     GL_CALL(glGetShaderInfoLog(vertexShader, 1024, NULL, infoLog));
    //     cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << endl;
    // }

    // // 编译片段着色器
    // GLuint fragmentShader;
    // GL_CALL(fragmentShader = glCreateShader(GL_FRAGMENT_SHADER));
    // GL_CALL(glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL));
    // GL_CALL(glCompileShader(fragmentShader));
    // // 检查编译错误
    // GL_CALL(glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success));
    // if (!success) {
    //     GL_CALL(glGetShaderInfoLog(fragmentShader, 1024, NULL, infoLog));
    //     cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << endl;
    // }

    // // 链接着色器程序
    // shaderProgram =  0;
    // GL_CALL(shaderProgram = glCreateProgram());
    // GL_CALL(glAttachShader(shaderProgram, vertexShader));
    // GL_CALL(glAttachShader(shaderProgram, fragmentShader));
    // GL_CALL(glLinkProgram(shaderProgram));
    // // 检查链接错误
    // GL_CALL(glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success));
    // if (!success) {
    //     GL_CALL(glGetProgramInfoLog(shaderProgram, 1024, NULL, infoLog));
    //     cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << endl;
    // }
    // // 删除着色器对象
    // GL_CALL(glDeleteShader(vertexShader));
    // GL_CALL(glDeleteShader(fragmentShader));
    // // 使用着色器程序
    // GL_CALL(glUseProgram(shaderProgram));
    

}

void prepareVAO() {

    float positions[] = {
        // 位置       
        -0.5f, -0.5f, 0.0f, // 左下角
         0.5f, -0.5f, 0.0f, // 右下角
         -0.5f,  0.5f, 0.0f,  // 顶部
         0.5f,  0.5f, 0.0f,  // 右上角
    };
    float colors[] = {
        // 颜色
        1.0f, 0.0f, 0.0f, // 红色
        0.0f, 1.0f, 0.0f, // 绿色
        0.0f, 0.0f, 1.0f, // 蓝色
        0.5f, 0.5f, 0.5f  // 灰色
    };
    float uvs[] = {
        // 纹理坐标
        0.0f, 0.0f, // 左下角
        1.0f, 0.0f, // 右下角
        0.0f, 1.0f, // 顶部
        1.0f, 1.0f, // 右上角
    };
    unsigned int indices[] = {
        0, 1, 2,  // 第一个三角形
        2, 1, 3,  // 第二个三角形
    };

    // 创建VBO
    GLuint posVbo, colorVbo;
    GL_CALL(glGenBuffers(1, &posVbo));
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, posVbo));
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW));
    // 创建颜色VBO
    GL_CALL(glGenBuffers(1, &colorVbo));
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, colorVbo));
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW));
    GLuint uvVbo;
    GL_CALL(glGenBuffers(1, &uvVbo));
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, uvVbo));
    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(uvs), uvs, GL_STATIC_DRAW));

    // 创建EBO
    GLuint ebo;
    GL_CALL(glGenBuffers(1, &ebo));
    GL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo));
    GL_CALL(glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW));
    // 创建VAO
    GL_CALL(glGenVertexArrays(1, &vao));
    GL_CALL(glBindVertexArray(vao));
    // 加入位置信息描述信息
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, posVbo));
    GL_CALL(glEnableVertexAttribArray(0));
    GL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0));
    // 加入颜色信息描述信息
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, colorVbo));
    GL_CALL(glEnableVertexAttribArray(1));
    GL_CALL(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0));

    // 加入纹理坐标描述信息
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, uvVbo));
    GL_CALL(glEnableVertexAttribArray(2));
    GL_CALL(glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0));

    // 绑定EBO到VAO
    GL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo));
    // 解绑VAO
    GL_CALL(glBindVertexArray(0));
    // 解绑VBO
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, 0));
    // 解绑EBO (注意：解绑EBO会导致VAO中的EBO绑定失效)
    // GL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));

}

void prepareTexture() {
    texture = new Texture("assets/textures/panda.jpg", 0);
    // int width, height, nrChannels;
    // stbi_set_flip_vertically_on_load(true); // 翻转y轴
    // unsigned char *data = stbi_load("assets/textures/panda.jpg", &width, &height, &nrChannels, STBI_rgb_alpha);
    // if (data) {
    //     cout << "Loaded texture: width=" << width << ", height=" << height << ", channels=" << nrChannels << endl;
    //     GLuint texture;
    //     GL_CALL(glGenTextures(1, &texture));
    //     GL_CALL(glActiveTexture(GL_TEXTURE0));
    //     GL_CALL(glBindTexture(GL_TEXTURE_2D, texture));
    //     // 设置纹理参数
    //     // 是指纹理包裹方式
    //     GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT));	
    //     GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT));
    //     // 过滤方式
    //     GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    //     GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    //     // 上传纹理数据
    //     GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
    //     GL_CALL(glGenerateMipmap(GL_TEXTURE_2D));

    // } else {
    //     cout << "Failed to load texture" << endl;
    // }
    // // 释放图像内存
    // stbi_image_free(data);
    
}


void mixTexture() {
    moonTexture = new Texture("assets/textures/moon.jpg", 0);
    pandaTexture = new Texture("assets/textures/panda.jpg", 1);
}   


void render() {
    // 清除颜色缓冲
    GL_CALL(glClear(GL_COLOR_BUFFER_BIT));
    // 使用着色器程序
    // GL_CALL(glUseProgram(shaderProgram));
    // 绑定当前的program
    shader->begin();
    shader->setFloat("time", (float)glfwGetTime());
    shader->setFloat("speed", 3.0f);
    // shader->setInt("sampler", 0); // 设置纹理采样器到纹理单元0
    shader->setInt("moonTexture", 0); // 设置纹理采样器到纹理单元0
    shader->setInt("pandaTexture", 1); // 设置纹理采样器到纹理单元1
    // 绑定纹理
    // 绑定VAO
    GL_CALL(glBindVertexArray(vao));
    // 绘制三角形
    // GL_CALL(glDrawArrays(GL_TRIANGLES, 0, 3));
    GL_CALL(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));
    // 解绑VAO
    GL_CALL(glBindVertexArray(0));
    // 解绑program
    shader->end();
}       



int main(int argc, char** argv)
{
    // 1.初始化glwfInit()
    if(!appInstance->initialize(800, 600)){
        cout << "Failed to initialize Application" << endl;
        return -1;
    }
    appInstance->setResizeCallback(onResize);
    appInstance->setKeyCallback(onKey);
    prepareShader();
    // prepareInterleavedBuffer();
    prepareVAO();
    // prepareTexture();
    mixTexture();
    // 初始化glad加载所有当前版本的OpenGL函数
    //  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    //     cout << "Failed to initialize GLAD" << endl;
    //     return -1;
    // }

    // 注册窗体大小变化回调函数
    // glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);
    // 注册键盘按键回调函数
    // glfwSetKeyCallback(window, keyCallback);

    // 设置视口
    GL_CALL(glViewport(0, 0, 800, 600));
    // 设置清除颜色
    GL_CALL(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));

    // prepare();

    while (appInstance->update()) {
        render();

    }
    appInstance->destroy();
    delete shader;
    delete texture;
    delete moonTexture;
    delete pandaTexture;
    return 0;
}
