#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// TODO: add ability to dont use shaders
uniform sampler2D ourTexture;
uniform bool isIntersection;

void main()
{
    FragColor = texture(ourTexture, TexCoord);
}