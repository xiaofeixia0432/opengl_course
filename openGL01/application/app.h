
#pragma once
#include <cstdint>

using ResizeCallback = void(*)(int width, int height);
using KeyBoarddCallback = void(*)(int key, int scancode, int action, int mods);

#define appInstance Application::getInstance()
class GLFWwindow;
class  Application {
public:
    ~Application();
   static Application* getInstance();
   void run();
   uint32_t getWidth() const { return m_width; }
   uint32_t getHeight() const { return m_height; }
   GLFWwindow* getWindow() const { return m_window; }
   void setWindow(GLFWwindow* window) { m_window = window; }
   void setWidth(uint32_t width) { m_width = width; }
   void setHeight(uint32_t height) { m_height = height; }
   bool initialize(uint32_t width, uint32_t height);
   bool update();
   void destroy();
   void setResizeCallback(ResizeCallback callback) { m_resizeCallback = callback; }  
   void setKeyCallback(KeyBoarddCallback callback) { m_keyCallback = callback; }      
private:
    static void frameBufferSizeCallback(GLFWwindow* window, int width, int height);
    static  void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static Application* m_instance;
    uint32_t m_width=0;
    uint32_t m_height=0;
    GLFWwindow* m_window=nullptr;
    ResizeCallback m_resizeCallback = nullptr;
    KeyBoarddCallback m_keyCallback = nullptr;
    Application();

};