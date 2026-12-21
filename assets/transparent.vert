#version 330 core
// transparent.vert - Reusable translucent / glass vertex shader
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec2 aUV;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec4 vColor;
out vec3 vNormal;
out vec2 vUV;

void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);
    gl_Position = projection * view * worldPos;

    FragPos = vec3(worldPos);
    vNormal = mat3(transpose(inverse(model))) * aNormal;
    vColor = aColor;
    vUV = aUV;
}
