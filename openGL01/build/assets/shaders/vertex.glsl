#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aUv;
out vec3 ourColor; // 向片段着色器输出颜色值
out vec3 position;  // 传递顶点位置到片段着色器
out vec2 uv; // 传递纹理坐标到片段着色器
uniform float time; // 时间变量
uniform float speed; // 速度变量
void main()
{
    float dx = 0.3;
    float offsetX = sin(time  * speed) * dx;
    float offsetY = cos(time) * 0.2;
    float deltaU = time *  0.3;
    //gl_Position = vec4(aPos.x + offsetX,aPos.y+offsetY,aPos.z, 1.0);
    gl_Position = vec4(aPos.x,aPos.y,aPos.z, 1.0);
    ourColor = aColor * (cos(time)+1.0)/2; // 将输入的颜色传递给片段着色器
    position = aPos; // 将顶点位置传递给片段着色器
    uv = vec2(aUv.x  + deltaU,  aUv.y); // 将纹理坐标传递给片段着色器
}
