#version 330 core
out vec4 FragColor;
in vec3 ourColor; // 从顶点着色器接收颜色值
in vec3 position;  // 接收顶点位置
in vec2 uv; // 接收纹理坐标
uniform sampler2D sampler; // 纹理采样器
uniform float time; // 时间变量
void main()
{
    float intensity = (sin(time) + 1.0) / 2.0; // 计算强度值
    //FragColor = vec4(vec3(intensity) + ourColor, 1.0f); // 使用传入的颜色值
    // FragColor = vec4(position,1.0f); // 使用传入的顶点位置
    FragColor = texture(sampler, uv); // 使用纹理颜色
}