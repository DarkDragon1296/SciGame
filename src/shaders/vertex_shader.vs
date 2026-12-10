#version 330 core
layout (location = 0) in vec3 aPos;
//layout (location = 1) in vec2 aTexCoord;
layout (location = 1) in vec2 aUV;
layout (location = 2) in float aLayer;

//out vec2 TexCoord;
out vec2 vUV;
flat out int vLayer;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    //TexCoord = aTexCoord;
    vLayer = int(aLayer);
    vUV = aUV;
} 