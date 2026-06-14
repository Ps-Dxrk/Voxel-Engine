#pragma once

#include "Chunk.h"

namespace Dark {

	class ChunkBatch
	{

	private:
		std::vector<std::unique_ptr<Chunk>> m_chunks{};

		//texture
		std::unique_ptr<Dark::Texture> DirtTex{};
		std::unique_ptr<Dark::Texture> StoneTex{};
		std::unique_ptr<Dark::Texture> GrassTex{};

		//opengl shit
		std::unique_ptr<Dark::VertexArray> m_vao{};
		std::unique_ptr<Dark::VertexBuffer> m_vbo{};
		std::unique_ptr<Dark::ElementBuffer> m_ebo{};
		std::unique_ptr<Dark::VertexBufferLayout> m_vbl{};
		std::unique_ptr<Dark::Shader> m_shader{};

	public:

		ChunkBatch(int nChunks, bool xAxis, bool zAxis);

		void BuildBatchMesh();

		void Render();

	};


}
