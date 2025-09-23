#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
out vec3 ourColor; // 向片段着色器输出颜色值
void main()
{
    gl_Position = vec4(aPos, 1.0);
    ourColor = aColor; // 将输入的颜色传递给片段着色器
}