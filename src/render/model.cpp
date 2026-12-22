#include "render/model.h"

#include <cstddef>
#include <iostream>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

namespace {

//position, normal and tex coords (locations 0, 1, 2 in model.vs)
struct Vertex {
    glm::vec3 position, normal;
    glm::vec2 texCoords;
};

Mesh uploadMesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    Mesh mesh;
    mesh.indexCount = static_cast<GLsizei>(indices.size());
    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));
    glBindVertexArray(0);
    return mesh;
}

glm::vec3 toGlm(const aiVector3D& v) { return glm::vec3(v.x, v.y, v.z); }

}

Model::Model(const std::string& path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
        return;
    }

    //the texture paths are relative to the folder of the model
    std::size_t slash = path.find_last_of('/');
    std::string directory = slash == std::string::npos ? "." : path.substr(0, slash);
    for (unsigned int i = 0; i < scene->mNumMeshes; i++)
        parts.push_back(loadPart(*scene->mMeshes[i], *scene, directory));
}

Model::Part Model::loadPart(const aiMesh& source, const aiScene& scene, const std::string& directory) {
    std::vector<Vertex> vertices(source.mNumVertices);
    for (unsigned int i = 0; i < source.mNumVertices; i++) {
        Vertex& v = vertices[i];
        v.position = toGlm(source.mVertices[i]);
        v.normal = source.HasNormals() ? toGlm(source.mNormals[i]) : glm::vec3(0.0f, 1.0f, 0.0f);
        v.texCoords = source.HasTextureCoords(0) ? glm::vec2(toGlm(source.mTextureCoords[0][i])) : glm::vec2(0.0f);
    }

    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < source.mNumFaces; i++) {
        const aiFace& face = source.mFaces[i];
        indices.insert(indices.end(), face.mIndices, face.mIndices + face.mNumIndices);
    }

    const aiMaterial& material = *scene.mMaterials[source.mMaterialIndex];

    // use values of material to create a Material object to pass to the shader
    aiColor3D ka(0.8, 0.8, 0.8), kd(0.8f, 0.8f, 0.8f), ks(0.05f, 0.05f, 0.05f);
    float shininess = 8.0f;
    material.Get(AI_MATKEY_COLOR_AMBIENT, ka); 
    material.Get(AI_MATKEY_COLOR_DIFFUSE, kd); 
    material.Get(AI_MATKEY_COLOR_SPECULAR, ks);
    material.Get(AI_MATKEY_SHININESS, shininess);
    //if the mtl has no Ka assimp gives black, so we use the diffuse color or the sides in shadow would be all black
    if (ka.IsBlack())
        ka = kd;
    
    glm::vec3 ambient = glm::vec3(ka.r, ka.g, ka.b);
    glm::vec3 diffuse = glm::vec3(kd.r, kd.g, kd.b);
    glm::vec3 specular = glm::vec3(ks.r, ks.g, ks.b);

    // clamps values if blender export gives values that are too high
    ambient = glm::min(ambient, glm::vec3(0.5f));
    specular = glm::min(specular, glm::vec3(0.05f));
    shininess = glm::clamp(shininess, 8.0f, 48.0f);
    Material mat = createMaterial(ambient, diffuse, specular, shininess);
    unsigned int texture = 0;
    aiString file;
    if (material.GetTexture(aiTextureType_DIFFUSE, 0, &file) == aiReturn_SUCCESS) {
        unsigned int& id = textures[file.C_Str()];
        if (!id) //false here since assimp already flipped the uvs (aiProcess_FlipUVs)
            id = loadTexture((directory + '/' + file.C_Str()).c_str(), GL_REPEAT, false);
        texture = id;
    } else {
        //materials without a texture get a white one, or they would be drawn black
        unsigned int& white = textures[""];
        if (!white) {
            const unsigned char pixel[] = { 255, 255, 255, 255 };
            glGenTextures(1, &white);
            glBindTexture(GL_TEXTURE_2D, white);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // no mipmaps
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
        }
        texture = white;
    }

    return { uploadMesh(vertices, indices), texture, mat };
}

void Model::draw(const Shader& shader) const {
    //no need to set the sampler in model.fs, it uses unit 0 by default
    glActiveTexture(GL_TEXTURE0);
    for (const Part& part : parts) {
        glBindTexture(GL_TEXTURE_2D, part.texture);
        setActiveMaterial(shader, part.material);
        drawMesh(part.mesh);
    }
}

Model::~Model() {
    for (Part& part : parts)
        deleteMesh(part.mesh);
    for (const auto& texture : textures)
        glDeleteTextures(1, &texture.second);
}
