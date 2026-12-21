#version 330 core
// skybox.vert - Reusable skybox vertex shader (cubemap, solid color, or gradient)
layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform mat4 projection;
uniform mat4 view;

void main()
{
    TexCoords = aPos;

    // Strip translation so the skybox remains centered on the camera
    mat4 viewNoTranslation = mat4(mat3(view));
    vec4 pos = projection * viewNoTranslation * vec4(aPos, 1.0);

    // Force depth = 1.0 so skybox renders behind all geometry (use GL_LEQUAL)
    gl_Position = pos.xyww;
}
