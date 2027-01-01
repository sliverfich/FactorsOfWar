#version 330 core
// water.frag - Reusable animated water surface shader (use with GL_BLEND)
in vec3 FragPos;
in vec4 vColor;
in vec3 vNormal;
in vec2 vUV;
in float vWaveHeight;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform vec3 shallowColor;
uniform vec3 deepColor;
uniform float alpha;
uniform float time;
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;

void main()
{
    float nLen = length(vNormal);
    vec3 baseNorm = nLen > 0.0001 ? vNormal / nLen : vec3(0.0, 1.0, 0.0);

    // Subtle fragment-level normal ripples for crisp highlights even on low-poly planes
    float rippleX = sin(FragPos.x * 2.5 + time * 1.8) * cos(FragPos.z * 2.1 - time * 1.3) * 0.05;
    float rippleZ = cos(FragPos.x * 2.0 - time * 1.4) * sin(FragPos.z * 2.7 + time * 1.6) * 0.05;
    vec3 norm = normalize(baseNorm + vec3(rippleX, 0.0, rippleZ));

    vec3 toLight = lightPos - FragPos;
    float lLen = length(toLight);
    vec3 lightDir = lLen > 0.0001 ? toLight / lLen : vec3(0.0, 1.0, 0.0);

    vec3 toView = viewPos - FragPos;
    float vLen = length(toView);
    vec3 viewDir = vLen > 0.0001 ? toView / vLen : vec3(0.0, 1.0, 0.0);

    vec3 safeLightColor = length(lightColor) > 0.0001 ? lightColor : vec3(1.0);
    vec3 safeShallow = length(shallowColor) > 0.0001 ? shallowColor : vec3(0.18, 0.65, 0.85);
    vec3 safeDeep = length(deepColor) > 0.0001 ? deepColor : vec3(0.04, 0.22, 0.45);
    float finalAlpha = alpha > 0.0001 ? clamp(alpha, 0.0, 1.0) : 0.78;

    // Blend deep and shallow color by wave height
    float crest = clamp(vWaveHeight * 0.5 + 0.5, 0.0, 1.0);
    vec3 waterBase = mix(safeDeep, safeShallow, crest);

    // Diffuse + ambient lighting
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 ambient = 0.3 * waterBase;
    vec3 diffuse = diff * 0.7 * safeLightColor * waterBase;

    // Specular sun glint
    vec3 halfVec = lightDir + viewDir;
    float hLen = length(halfVec);
    vec3 halfwayDir = hLen > 0.0001 ? halfVec / hLen : norm;
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 96.0);
    vec3 specular = 0.8 * spec * safeLightColor;

    // Fresnel sky reflection sheen at grazing angles
    float fresnel = pow(1.0 - max(dot(norm, viewDir), 0.0), 4.0);
    vec3 skyReflect = vec3(0.57, 0.93, 1.0); // matches sky RGB(145, 237, 255)
    vec3 color = mix(ambient + diffuse, skyReflect, fresnel * 0.45) + specular;

    // Subtle crest foam tint on peak waves
    float foam = smoothstep(0.65, 1.0, vWaveHeight);
    color = mix(color, vec3(0.92, 0.97, 1.0), foam * 0.3);

    float outAlpha = clamp(finalAlpha + fresnel * 0.15, 0.0, 1.0);
    if (fogEnd > fogStart) {
        float dist = length(FragPos - viewPos);
        float fogFactor = clamp((dist - fogStart) / (fogEnd - fogStart), 0.0, 1.0);
        fogFactor = fogFactor * fogFactor * (3.0 - 2.0 * fogFactor);
        color = mix(color, fogColor, fogFactor);
        outAlpha = mix(outAlpha, 1.0, fogFactor * 0.85);
    }

    FragColor = vec4(color, outAlpha);
}
