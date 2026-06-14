#pragma once

#include "Main/OpenGL/VertexArray.h"
#include "Main/OpenGL/VertexBuffer.h"
#include "Main/OpenGL/ElementBuffer.h"
#include "Main/OpenGL/VertexBufferLayout.h"
#include "Main/OpenGL/Shader/shader.h"

namespace Dark {

	struct Vertex {
		glm::vec3 position;
		glm::vec3 color;
		glm::vec3 uv;
		uint32_t texID;
	};

	enum class BlockType : uint8_t {
		AIR = 0,
		STONE,
		GRASS
	};

	class Chunk
	{

		float m_chunkX{}, m_chunkY{}, m_chunkZ{};

		std::vector<BlockType> m_blocks{};

		//opengl shit
		std::unique_ptr<Dark::VertexArray> m_vao{};
		std::unique_ptr<Dark::VertexBuffer> m_vbo{};
		std::unique_ptr<Dark::ElementBuffer> m_ebo{};
		std::unique_ptr<Dark::VertexBufferLayout> m_vbl{};
		std::unique_ptr<Dark::Shader> m_shader{};

		void GenTerrain();
		void BuildMesh();

	public:
		Chunk(float cx, float cy, float cz);

		void Render();

	};

}
