#ifndef MODEL_H
#define MODEL_H

#include <map>
#include <string>
#include <vector>
#include <glm/glm.hpp>

#include "render/gl_utils.h"
#include "render/shader_s.h"
#include "lighting.h"
struct aiMesh;
struct aiScene;

//3d model loaded from a file with assimp, for the things we make in blender
//draw it with shaders/model.vs and .fs, set model, view and projection first
class Model {
public:
    explicit Model(const std::string& path);
    ~Model();
    //no copies, or the opengl objects get deleted twice
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    void draw(const Shader& shader) const;

private:
    //one part for each material
    struct Part {
        Mesh mesh;
        unsigned int texture; //0 if the material has only a color
        Material material;
    };

    std::vector<Part> parts;
    std::map<std::string, unsigned int> textures; //file name -> texture, so we load each image once

    Part loadPart(const aiMesh& source, const aiScene& scene, const std::string& directory);
};

#endif
