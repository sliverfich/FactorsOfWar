#version 330 core
// basicLight.frag - Reusable ambient + diffuse lit shader
in vec4 vColor;
in vec3 vNormal;
in vec3 FragPos;
in vec2 vUV;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;

void main()
{
    float nLen = length(vNormal);
    vec3 norm = nLen > 0.0001 ? vNormal / nLen : vec3(0.0, 1.0, 0.0);

    vec3 toLight = lightPos - FragPos;
    float lLen = length(toLight);
    vec3 lightDir = lLen > 0.0001 ? toLight / lLen : vec3(0.0, 1.0, 0.0);

    // diffuse lighting
    float diff = max(dot(norm, lightDir), 0.0);

    // ambient so object stays readable when facing away from the light
    vec3 ambient = 0.26 * vColor.rgb;
    vec3 result = ambient + diff * lightColor * vColor.rgb;

    if (fogEnd > fogStart) {
        float dist = length(FragPos - viewPos);
        float fogFactor = clamp((dist - fogStart) / (fogEnd - fogStart), 0.0, 1.0);
        fogFactor = fogFactor * fogFactor * (3.0 - 2.0 * fogFactor);
        result = mix(result, fogColor, fogFactor);
    }

    FragColor = vec4(result, vColor.a);
}
