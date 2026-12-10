#version 330 core
//in vec2 TexCoord;
in vec2 vUV;
flat in int vLayer;

uniform sampler2DArray uTiles;

out vec4 FragColor;

//uniform sampler2D ourTexture;
uniform bool isTextured = false;

void main()
{
    if (isTextured) {
        //FragColor = texture(ourTexture, TexCoord);
        FragColor = texture(uTiles, vec3(vUV, float(vLayer)));
    } else {
        FragColor = vec4(1.0, 0.0, 1.0, 1.0);
    }
}