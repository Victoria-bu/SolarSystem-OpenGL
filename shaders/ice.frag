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
uniform float transparency;

void main()
{
    vec4 texColor = texture(texture1, TexCoord);
    
    // Якщо альфа-канал малий - відкинути
    if (texColor.a < 0.05) discard; 
    
    // Освітлення для блискіток
    vec3 norm = normalize(Normal);
    
    // Освітлення від Сонця
    vec3 lightDir1 = normalize(lightPos1 - FragPos);
    float diff1 = max(dot(norm, lightDir1), 0.0);
    vec3 diffuse1 = diff1 * lightColor1 * 0.3; 
    
    // Освітлення від синього джерела
    vec3 lightDir2 = normalize(lightPos2 - FragPos);
    float diff2 = max(dot(norm, lightDir2), 0.0);
    vec3 diffuse2 = diff2 * lightColor2 * 0.2; 
    
    // Світіння навколо
    float glow = 0.5 + 0.4 * sin(TexCoord.x * 15.0 + TexCoord.y * 15.0);
    
    // Фінальний колір 
    vec3 result = texColor.rgb * (0.6 + diffuse1 + diffuse2 + glow * 0.4);
    
    FragColor = vec4(result, texColor.a * transparency * 0.8); // ×0.8 замість ×0.5
}