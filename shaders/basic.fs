#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D texture1;
uniform vec3 viewPos;
uniform bool unlit;
struct Material {
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};
uniform Material material;

struct Light {
	vec3 position;
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float constant;
	float linear;
	float quadratic;
};
uniform Light light;

void main()
{	
	vec4 textureColor = texture(texture1, TexCoord);

	if (unlit) {
    	FragColor = vec4(textureColor.rgb, 1.0);
    return;
	}
	vec3 distFromLight = light.position - FragPos;
	float dist = length(distFromLight);
	// ambient
	vec3 ambient = light.ambient * material.ambient;

	// diffuse
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(distFromLight);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse;
	diffuse = light.diffuse * (diff * material.diffuse);
	// specular 
	vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    // no highlight on faces turned away from the light
    float spec = diff > 0.0 ? pow(max(dot(viewDir, reflectDir), 0.0), material.shininess) : 0.0;
    vec3 specular = light.specular * (spec * material.specular);

	float attenuation = min(1.0/(light.constant + light.linear*dist + light.quadratic*dist*dist), 1.0);
    FragColor = vec4((ambient + diffuse*attenuation) * textureColor.rgb + specular*attenuation, 1.0);


}
