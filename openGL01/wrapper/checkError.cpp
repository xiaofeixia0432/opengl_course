#include "checkError.h"
#include <glad/glad.h>
#include <iostream>
#include <string>
#include <assert.h>
using namespace std;
void checkError()
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        string error;
        switch (err) {
        case GL_INVALID_OPERATION:      error = "INVALID_OPERATION";      break;
        case GL_INVALID_ENUM:           error = "INVALID_ENUM";           break;
        case GL_INVALID_VALUE:          error = "INVALID_VALUE";          break;
        case GL_OUT_OF_MEMORY:          error = "OUT_OF_MEMORY";          break;
        case GL_INVALID_FRAMEBUFFER_OPERATION:  error = "INVALID_FRAMEBUFFER_OPERATION";  break;
        default:                        error = "UNKNOWN_ERROR";          break;
        }
        cout << "OpenGL Error: " << error << endl;
        assert(false);
    }
}
