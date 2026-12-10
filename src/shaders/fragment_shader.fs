#version 330 core
//in vec2 TexCoord;
in vec2 vUV;
flat in int vLayer;

out vec4 FragColor;

uniform sampler2DArray uTiles;
uniform bool isTextured = false;

void main()
{
    if (isTextured) {
        FragColor = texture(uTiles, vec3(vUV, float(vLayer)));
    } else {
        FragColor = vec4(1.0, 0.0, 1.0, 1.0);
    }
}