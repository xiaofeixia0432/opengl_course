

#include "app.h"
#include <cstdint>
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
using namespace std;

Application* Application::m_instance = nullptr;

Application* Application::getInstance() {
    if (m_instance == nullptr) {
        m_instance = new Application();
    }
    return m_instance;
}

void Application::run() {
    cout << "Application is running." << endl;
}

bool Application::initialize(uint32_t width, uint32_t height)
{
    // 1.初始化glwfInit()
    if (!glfwInit()){
        cout << "Failed to initialize GLFW" << endl;
        return false;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    m_window = glfwCreateWindow(width, height, "OpenGL Window", NULL, NULL);
    if (!m_window) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate(); 
        return false; 
    }
    glfwMakeContextCurrent(m_window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        glfwTerminate();
        return false;
    }
    glfwSetFramebufferSizeCallback(m_window, frameBufferSizeCallback);
    // this 就是当前全局唯一的 Application 实例
    glfwSetWindowUserPointer(m_window, this);

    // 响应键盘监听事件
    glfwSetKeyCallback(m_window, keyCallback);
    // 注册窗体大小变化回调函数
    // glfwSetFramebufferSizeCallback(m_window, frameBufferSizeCallback);
    // 注册键盘按键回调函数
    // glfwSetKeyCallback(m_window, keyCallback);
    // 设置视口
    // glViewport(0, 0, 800, 600);
    // 设置清除颜色
    // glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    cout << "Application initialized successfully." << endl;
    return true;
}

bool Application::update()
{
    if (glfwWindowShouldClose(m_window)) {
        return false;
    }
    glfwPollEvents();
    glfwSwapBuffers(m_window);

    return true;
}

void Application::destroy()
{
    glfwTerminate();

}

void Application::frameBufferSizeCallback(GLFWwindow *window, int width, int height)
{
    cout << "width:" << width << " height:" << height << endl;
    Application* self = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (self && self->m_resizeCallback) {
        self->m_resizeCallback(width, height);
    }
}

void Application::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    cout<<"key:" << key << " scancode:" << scancode << " action:" << action << " mods:" << mods << endl;
    Application* self = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (self && self->m_keyCallback) {
        self->m_keyCallback(key, scancode, action, mods);
    }
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true); // 设置窗体关闭标志
    }
}

Application::Application() {
    // Constructor implementation (if needed)
}
