#pragma once

#include "Main/CoreApp/Renderer.h"

#include "Main/OpenGL/VertexArray.h"
#include "Main/OpenGL/VertexBuffer.h"
#include "Main/OpenGL/ElementBuffer.h"
#include "Main/OpenGL/VertexBufferLayout.h"
#include "Main/OpenGL/Shader/shader.h"

#include "Main/OpenGL/Texture/Texture.h"

#include "VoxelData.h"

namespace Dark {

	enum class BlockType : uint8_t {
		AIR = 0,
		DIRT,
		GRASS,
		STONE
	};

	class Chunk
	{

		float m_chunkX{}, m_chunkY{}, m_chunkZ{};

		std::vector<BlockType> m_blocks{};

		void GenTerrain();

		//helper function
		void PushFaceVertex(Cube::Face face, float texID, const glm::vec3& blockWorldPos,
			 std::vector<Vertex>& vertices, std::vector<uint32_t>& indices, int& vertexOffset);

	public:
		Chunk(float cx, float cy, float cz);
		void BuildMesh(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices, int& vertexOffset);

	};

}
