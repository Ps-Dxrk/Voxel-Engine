#include "pch.h"
#include "VoxelData.h"

namespace Dark{

    std::vector<glm::vec3> Cube::vertexCoords{
        //FRONT FACE
        glm::vec3{0.0f, 0.0f,  0.0f}, // 0: Bottom-Left
        glm::vec3{1.0f, 0.0f,  0.0f}, // 1: Bottom-Right
        glm::vec3{1.0f, 1.0f,  0.0f}, // 2: Top-Right
        glm::vec3{0.0f, 1.0f,  0.0f}, // 3: Top-Left

        //BACK FACE
        glm::vec3{1.0f, 0.0f, -1.0f}, // 4: Bottom-Left
        glm::vec3{0.0f, 0.0f, -1.0f}, // 5: Bottom-Right
        glm::vec3{0.0f, 1.0f, -1.0f}, // 6: Top-Right
        glm::vec3{1.0f, 1.0f, -1.0f}, // 7: Top-Left

        //LEFT FACE
        glm::vec3{0.0f, 0.0f, -1.0f}, // 8: Bottom-Left
        glm::vec3{0.0f, 0.0f,  0.0f}, // 9: Bottom-Right
        glm::vec3{0.0f, 1.0f,  0.0f}, // 10: Top-Right
        glm::vec3{0.0f, 1.0f, -1.0f}, // 11: Top-Left

        //RIGHT FACE
        glm::vec3{1.0f, 0.0f,  0.0f}, // 12: Bottom-Left
        glm::vec3{1.0f, 0.0f, -1.0f}, // 13: Bottom-Right
        glm::vec3{1.0f, 1.0f, -1.0f}, // 14: Top-Right
        glm::vec3{1.0f, 1.0f,  0.0f}, // 15: Top-Left

        //TOP FACE
        glm::vec3{0.0f, 1.0f,  0.0f}, // 16: Bottom-Left
        glm::vec3{1.0f, 1.0f,  0.0f}, // 17: Bottom-Right
        glm::vec3{1.0f, 1.0f, -1.0f}, // 18: Top-Right
        glm::vec3{0.0f, 1.0f, -1.0f}, // 19: Top-Left

        //BOTTOM FACE
        glm::vec3{0.0f, 0.0f, -1.0f}, // 20: Bottom-Left
        glm::vec3{1.0f, 0.0f, -1.0f}, // 21: Bottom-Right
        glm::vec3{1.0f, 0.0f,  0.0f}, // 22: Top-Right
        glm::vec3{0.0f, 0.0f,  0.0f}  // 23: Top-Left
    };

    std::vector<uint32_t> Cube::indices{
        0,  1,  2,  2,  3,  0,  // Front Face
        4,  5,  6,  6,  7,  4,  // Back Face
        8,  9,  10, 10, 11, 8,  // Left Face
        12, 13, 14, 14, 15, 12, // Right Face
        16, 17, 18, 18, 19, 16, // Top Face
        20, 21, 22, 22, 23, 20  // Bottom Face
    };

    std::vector<glm::vec2> Cube::textureCoords{
        // Front
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Back
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Left
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Right
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Top
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f},
        // Bottom
        glm::vec2{0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}, glm::vec2{0.0f, 1.0f}
    };

    std::vector<glm::ivec3> Cube::normals{

        glm::ivec3{0, 0, 1}, //FRONT

        glm::ivec3{0, 0, -1}, //BACK

        glm::ivec3{-1, 0, 0}, //LEFT

        glm::ivec3{1, 0, 0}, //RIGHT

        glm::ivec3{0, 1, 0}, //TOP

        glm::ivec3{0, -1, 0}, //BOTTOM

    };

}