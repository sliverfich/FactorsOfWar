#version 330 core
// skybox.frag - Reusable skybox shader supporting cubemap, solid color, or vertical gradient
in vec3 TexCoords;
out vec4 FragColor;

uniform samplerCube skybox;
uniform bool useCubemap;
uniform bool useGradient;
uniform vec3 skyColor;
uniform vec3 horizonColor;
uniform vec3 zenithColor;

void main()
{
    if (useCubemap)
    {
        FragColor = texture(skybox, TexCoords);
        return;
    }

    if (useGradient)
    {
        vec3 dir = normalize(TexCoords);
        float t = clamp(dir.y * 0.5 + 0.5, 0.0, 1.0);
        FragColor = vec4(mix(horizonColor, zenithColor, t), 1.0);
        return;
    }

    FragColor = vec4(skyColor, 1.0);
}
