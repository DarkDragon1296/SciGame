#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// TODO: add ability to dont use textures
uniform sampler2D ourTexture;
uniform bool isTextured = false;

void main()
{
    if (isTextured) {
        FragColor = texture(ourTexture, TexCoord);
    } else {
        FragColor = vec4(1.0, 0.0, 1.0, 1.0);
    }
}