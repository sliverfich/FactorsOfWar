#version 330 core
// transparent.frag - Reusable translucent / glass shader (use with GL_BLEND)
in vec3 FragPos;
in vec4 vColor;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform float alpha;
uniform bool useAlphaOverride;
uniform bool useTexture;
uniform sampler2D albedoTex;

void main()
{
    vec4 baseSample = useTexture ? texture(albedoTex, vUV) * vColor : vColor;
    float finalAlpha = useAlphaOverride ? clamp(alpha, 0.0, 1.0) : baseSample.a;

    if (finalAlpha <= 0.001)
    {
        discard;
    }

    float nLen = length(vNormal);
    vec3 norm = nLen > 0.0001 ? vNormal / nLen : vec3(0.0, 1.0, 0.0);

    vec3 toLight = lightPos - FragPos;
    float lLen = length(toLight);
    vec3 lightDir = lLen > 0.0001 ? toLight / lLen : vec3(0.0, 1.0, 0.0);

    vec3 toView = viewPos - FragPos;
    float vLen = length(toView);
    vec3 viewDir = vLen > 0.0001 ? toView / vLen : vec3(0.0, 0.0, 1.0);

    vec3 safeLightColor = length(lightColor) > 0.0001 ? lightColor : vec3(1.0);

    // Ambient + diffuse
    vec3 ambient = 0.25 * baseSample.rgb;
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * safeLightColor * baseSample.rgb;

    // Blinn-Phong specular highlight for glossy translucent surfaces
    vec3 halfVec = lightDir + viewDir;
    float hLen = length(halfVec);
    vec3 halfwayDir = hLen > 0.0001 ? halfVec / hLen : norm;
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 64.0);
    vec3 specular = 0.5 * spec * safeLightColor;

    // Fresnel edge boost so glass silhouettes read clearly
    float fresnel = pow(1.0 - max(dot(norm, viewDir), 0.0), 3.0);
    vec3 result = ambient + diffuse + specular + fresnel * 0.2 * safeLightColor;

    FragColor = vec4(result, clamp(finalAlpha + fresnel * 0.15, 0.0, 1.0));
}
