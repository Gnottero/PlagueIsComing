#ifndef LIGHTING_H
#define LIGHTING_H

#include <glm/glm.hpp>
#include "shader_s.h"

struct Material{
    glm::vec3 ambient = glm::vec3(1.0f);
    glm::vec3 diffuse = glm::vec3(1.0f);
    glm::vec3 specular = glm::vec3(1.0f);
    float shininess = 32.0f;
};

struct Light{
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 ambient = glm::vec3(0.0f);
    glm::vec3 diffuse = glm::vec3(0.0f);
    glm::vec3 specular = glm::vec3(0.0f);
    float constant = 1.0f;
    float linear = 0.14f;
    float quadratic = 0.07f;

};

Material createMaterial(glm::vec3 ambient, glm::vec3 diffusion, glm::vec3 specular, float shininess);
void setActiveMaterial(Shader& ourShader, Material& mat);
Light createLight(glm::vec3 position, glm::vec3 ambient, glm::vec3 diffusion, glm::vec3 specular, float constant, float linear, float quadratic);
void setActiveLight(Shader& ourShader, Light& light);

#endif