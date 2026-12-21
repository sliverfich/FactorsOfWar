#version 330 core
// basicDark.frag - Reusable dark / low-ambient lit shader
in vec4 vColor;
in vec3 vNormal;
in vec3 FragPos;
in vec2 vUV;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 lightColor;

void main()
{
    float nLen = length(vNormal);
    vec3 norm = nLen > 0.0001 ? vNormal / nLen : vec3(0.0, 1.0, 0.0);

    vec3 toLight = lightPos - FragPos;
    float lLen = length(toLight);
    vec3 lightDir = lLen > 0.0001 ? toLight / lLen : vec3(0.0, 1.0, 0.0);

    // subdued diffuse lighting for a darker appearance
    float diff = max(dot(norm, lightDir), 0.0) * 0.6;

    // low ambient keeps silhouettes visible without washing out shadows
    vec3 ambient = 0.1 * vColor.rgb;
    vec3 result = ambient + diff * lightColor * vColor.rgb;

    FragColor = vec4(result, vColor.a);
}
