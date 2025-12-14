#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;

uniform sampler2D texture1;
uniform vec3 lightPos1;
uniform vec3 lightColor1;
uniform vec3 lightPos2;
uniform vec3 lightColor2;
uniform vec3 viewPos;
uniform bool isSun;

void main()
{
    vec3 materialColor = texture(texture1, TexCoord).rgb;
    
    // Сонце
    if (isSun) {
        FragColor = vec4(materialColor * 2.0, 1.0);
        return;
    }
    
    vec3 norm = normalize(Normal);
    
    // 1. Сонце (тепле)
    vec3 lightDir1 = normalize(lightPos1 - FragPos);
    float diff1 = max(dot(norm, lightDir1), 0.0);
    vec3 diffuse1 = diff1 * lightColor1 * 0.8;  // 80% інтенсивності
    
    // 2. Синє світло зверху (холодне)
    vec3 lightDir2 = normalize(lightPos2 - FragPos);
    float diff2 = max(dot(norm, lightDir2), 0.0);
    vec3 diffuse2 = diff2 * lightColor2 * 0.5;  // 50% інтенсивності
    
    // 3. Атмосферне освітлення (з обох джерел)
    float ambientStrength = 0.2;
    vec3 ambient1 = ambientStrength * 0.7 * lightColor1;  // Теплий відтінок
    vec3 ambient2 = ambientStrength * 0.3 * lightColor2;  // Холодний відтінок
    vec3 ambient = (ambient1 + ambient2) * materialColor;
    
    // 4. Комбінуємо
    vec3 result = (ambient + diffuse1 + diffuse2) * materialColor;
    
    // Обмежуємо яскравість
    result = min(result, vec3(1.0));
    
    FragColor = vec4(result, 1.0);
}