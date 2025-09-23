#version 330 core
out vec4 FragColor;
in vec3 ourColor; // 从顶点着色器接收颜色值
void main()
{
    FragColor = vec4(ourColor, 1.0); // 使用传入的颜色值
}