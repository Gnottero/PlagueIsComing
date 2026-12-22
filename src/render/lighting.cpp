#include "render/lighting.h"

void setActiveMaterial(const Shader& ourShader, const Material& material){
    ourShader.setVec3("material.ambient", material.ambient);
    ourShader.setVec3("material.diffuse", material.diffuse);
    ourShader.setVec3("material.specular", material.specular);
    ourShader.setFloat("material.shininess", material.shininess);
}

Material createMaterial(glm::vec3 ambient, glm::vec3 diffusion, glm::vec3 specular, float shininess){
    Material mat;
    mat.ambient = ambient;
    mat.diffuse = diffusion;
    mat.specular = specular;
    mat.shininess = shininess;
    return mat;
}

Light createLight(glm::vec3 position, glm::vec3 ambient, glm::vec3 diffusion, glm::vec3 specular, float constant, float linear, float quadratic){
    Light light;
    light.position = position;
    light.ambient = ambient;
    light.diffuse = diffusion;
    light.specular = specular;
    light.constant = constant;
    light.linear = linear;
    light.quadratic = quadratic;

    return light;
}


void setActiveLight(const Shader& ourShader,const Light& light){
    ourShader.setVec3("light.position", light.position);
    ourShader.setVec3("light.ambient", light.ambient);
    ourShader.setVec3("light.diffuse", light.diffuse);
    ourShader.setVec3("light.specular", light.specular);
    ourShader.setFloat("light.constant", light.constant);
    ourShader.setFloat("light.linear", light.linear);
    ourShader.setFloat("light.quadratic", light.quadratic);

}
