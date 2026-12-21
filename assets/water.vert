#version 330 core
// water.vert - Reusable animated water surface vertex shader
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec2 aUV;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float time;
uniform float waveAmplitude;
uniform float waveFrequency;
uniform float waveSpeed;

out vec3 FragPos;
out vec4 vColor;
out vec3 vNormal;
out vec2 vUV;
out float vWaveHeight;

void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);

    float amp = waveAmplitude;
    float freq = waveFrequency > 0.0001 ? waveFrequency : 0.8;
    float speed = waveSpeed > 0.0001 ? waveSpeed : 1.5;

    float waveH = 0.0;
    vec3 displacedNormal = aNormal;

    if (amp > 0.0001)
    {
        float phase1 = worldPos.x * freq + time * speed;
        float phase2 = worldPos.z * freq * 0.85 - time * speed * 0.7;
        float phase3 = (worldPos.x + worldPos.z) * freq * 0.5 + time * speed * 1.1;

        waveH = (sin(phase1) * 0.5 + cos(phase2) * 0.35 + sin(phase3) * 0.15) * amp;
        worldPos.y += waveH;

        // Analytical partial derivatives for rippled surface lighting
        float dHdx = (cos(phase1) * 0.5 * freq + cos(phase3) * 0.15 * freq * 0.5) * amp;
        float dHdz = (-sin(phase2) * 0.35 * freq * 0.85 + cos(phase3) * 0.15 * freq * 0.5) * amp;
        displacedNormal = normalize(vec3(-dHdx, 1.0, -dHdz));
        vNormal = displacedNormal;
    }
    else
    {
        vNormal = mat3(transpose(inverse(model))) * aNormal;
    }

    gl_Position = projection * view * worldPos;

    FragPos = vec3(worldPos);
    vColor = aColor;
    vUV = aUV;
    vWaveHeight = amp > 0.0001 ? waveH / amp : 0.0;
}
