#include "texture.h"
#include "checkError.h"       // OpenGL错误检查工具
#include <iostream>            // 标准输入输出流
#include "../application/stb_image.h"
using namespace std;
Texture::Texture(const std::string &path, unsigned int unit)
{
    int nrChannels;
    m_unit = unit;
    if (path.empty()) {
        cout << "Empty texture path provided." << endl;
        return;
    }
    stbi_set_flip_vertically_on_load(true); // 翻转y轴
    unsigned char *data = stbi_load(path.c_str(), &m_width, &m_height, &nrChannels, STBI_rgb_alpha);
    if (data) {
        cout << "Loaded texture: width=" << m_width << ", height=" << m_height << ", channels=" << nrChannels << endl;
        GL_CALL(glGenTextures(1, &m_texture));
        GL_CALL(glActiveTexture(GL_TEXTURE0  + m_unit));
        GL_CALL(glBindTexture(GL_TEXTURE_2D, m_texture));
        // 设置纹理参数
        // 是指纹理包裹方式
        GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT));	
        GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT));
        // 过滤方式
        GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
        GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
        // 上传纹理数据
        GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
        GL_CALL(glGenerateMipmap(GL_TEXTURE_2D));

    } else {
        cout << "Failed to load texture" << endl;
    }
    // 释放图像内存
    stbi_image_free(data);    
}

Texture::~Texture()
{
    if(m_texture != 0) {
        GL_CALL(glDeleteTextures(1, &m_texture));
        m_texture = 0;
    }

}

void Texture::bind()
{
    // 激活纹理单元并绑定纹理
    GL_CALL(glActiveTexture(GL_TEXTURE0 + m_unit));
    GL_CALL(glBindTexture(GL_TEXTURE_2D, m_texture));
}
