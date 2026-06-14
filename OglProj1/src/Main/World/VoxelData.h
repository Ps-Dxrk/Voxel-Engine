#pragma once

namespace Dark {

	class Cube {

		static std::vector<glm::vec3> vertexCoords;
		static std::vector<uint32_t> indices;
		static std::vector<glm::vec2> textureCoords;
		static std::vector<glm::vec3> normals;

	public:

		static inline const std::vector<glm::vec3>& getVertexCoords() { return vertexCoords; };
		static inline const std::vector<glm::vec3>& getVertexNormals()  { return normals; }
		static inline const std::vector<glm::vec2>& getTextureCoords() { return textureCoords; }
		static inline const std::vector<uint32_t>& getIndices() { return indices; }

	};

}
