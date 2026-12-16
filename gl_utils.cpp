#include "gl_utils.h"
#include "stb_image.h"

#include <iostream>

// ---------------------------------------------------------------------------
// Window / context
// ---------------------------------------------------------------------------

GLFWwindow* createWindow(int width, int height, const char* title) {
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return nullptr;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return nullptr;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return nullptr;
    }
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    glViewport(0, 0, w, h);    
    return window;
}

// ---------------------------------------------------------------------------
// Textures
// ---------------------------------------------------------------------------

unsigned int loadTexture(const char* path, GLint wrap, bool flipY) {
    unsigned int id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(flipY);
    // always ask for 4 channels: whatever is in the file (gray, gray + alpha, RGB, RGBA)
    // stb converts it to RGBA, so the data always matches what we tell opengl
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, STBI_rgb_alpha);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else {
        std::cout << "Failed to load texture: " << path << std::endl;
    }
    stbi_image_free(data);
    return id;
}

// ---------------------------------------------------------------------------
// Meshes
// ---------------------------------------------------------------------------

static constexpr int FLOATS_PER_VERTEX = 8; // x y z normals u v

Mesh createMesh(const float* vertices, std::size_t vertexBytes,
                const unsigned int* indices, std::size_t indexBytes) {
    Mesh mesh;
    mesh.indexCount = static_cast<GLsizei>(indexBytes / sizeof(unsigned int));

    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertexBytes, vertices, GL_STATIC_DRAW);
    // the VAO remembers which EBO is bound, so don't unbind it while the VAO is active
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexBytes, indices, GL_STATIC_DRAW);

    const GLsizei stride = FLOATS_PER_VERTEX * sizeof(float);
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    // normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // texture coord attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    return mesh;
}

Mesh createCube() {
    // 4 vertices per face
    static const float vertices[] = {
        // positions          // normals         // tex coords
        // back
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f, 1.0f,
        // front
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  0.0f, 1.0f,
        // left
        -0.5f,  0.5f,  0.5f,  -1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  -1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  -1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  -1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        // right
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        // bottom
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,  0.0f, 0.0f,
        // top
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f
    };
    // counter-clockwise seen from outside, needed for face culling
    static const unsigned int indices[] = {
         0,  3,  2,    2,  1,  0, // back
         4,  5,  6,    6,  7,  4, // front
         8,  9, 10,   10, 11,  8, // left
        12, 15, 14,   14, 13, 12, // right
        16, 17, 18,   18, 19, 16, // bottom
        20, 23, 22,   22, 21, 20  // top
    };
    return createMesh(vertices, sizeof(vertices), indices, sizeof(indices));
}

Mesh createPlane(float size, float tileSize) {
    const float s = size / 2.0f;     // half the side, the plane goes from -s to s
    const float t = size / tileSize; // how many times the texture fits on one side
    const float vertices[] = {
        // positions   //normals          // tex coords
        -s, 0.0f, -s,  0.0, 1.0, 0.0,     0.0f, t,
         s, 0.0f, -s,  0.0, 1.0, 0.0,     t,    t,
         s, 0.0f,  s,  0.0, 1.0, 0.0,     t,    0.0f,
        -s, 0.0f,  s,  0.0, 1.0, 0.0,     0.0f, 0.0f
    };
    // counter-clockwise seen from above
    const unsigned int indices[] = {
        0, 3, 2,
        2, 1, 0
    };
    return createMesh(vertices, sizeof(vertices), indices, sizeof(indices));
}

Mesh createVerticalFlatQuad(float height, float width, float tileSize) {
    const float hh = height / 2.0f;     
    const float hw = width / 2.0f;      

    const float u = width / tileSize;  
    const float v = height / tileSize; 

    const float vertices[] = {
        // positions     //normals          // tex coords
        -hw, -hh, 0.0f,  0.0, 0.0, 1.0,     0.0f, 0.0f,
         hw, -hh, 0.0f,  0.0, 0.0, 1.0,     u,    0.0f,
         hw,  hh, 0.0f,  0.0, 0.0, 1.0,     u,    v,
        -hw,  hh, 0.0f,  0.0, 0.0, 1.0,     0.0f, v
    };
    // counter-clockwise seen from +z, which is the side that faces the room
    const unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };
    return createMesh(vertices, sizeof(vertices), indices, sizeof(indices));
}

Material createMaterial(glm::vec3 ambient, glm::vec3 diffusion, glm::vec3 specular, float shininess){
    Material mat;
    mat.ambient = ambient;
    mat.diffusion = diffusion;
    mat.specular = specular;
    mat.shininess = shininess;
    return mat;
}

void drawMesh(const Mesh& mesh) {
    glBindVertexArray(mesh.VAO);
    glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
}

void deleteMesh(Mesh& mesh) {
    if (mesh.VAO) glDeleteVertexArrays(1, &mesh.VAO);
    if (mesh.VBO) glDeleteBuffers(1, &mesh.VBO);
    if (mesh.EBO) glDeleteBuffers(1, &mesh.EBO);
    mesh = Mesh{};
}

void setActiveMaterial(Shader ourShader, Material material){
    ourShader.setVec3("material.ambient", material.ambient);
    ourShader.setVec3("material.diffuse", material.diffusion);
    ourShader.setVec3("material.specular", material.specular);
    ourShader.setFloat("material.shininess", material.shininess);
}
