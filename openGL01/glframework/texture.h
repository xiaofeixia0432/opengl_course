#pragma once
#include "core.h"
#include <string>

class Texture {
public:
    Texture(const std::string& path="",unsigned int unit=0);
    ~Texture();
    bool loadFromFile(const char* filename, bool flipY = true);
    void bind();
    GLuint getID() const { return m_texture; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
private:
    GLuint m_texture = 0;
    int m_width = 0;
    int m_height = 0;
    int m_unit = 0;
};