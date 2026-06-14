#include "pch.h"
#include "ChunkBatch.h"

#include "Main/CoreApp/Renderer.h"

#include "VoxelData.h"

#include "Camera.h"

namespace Dark {


	ChunkBatch::ChunkBatch(int nChunks, bool xAxis, bool zAxis) {

		DirtTex = std::make_unique<Dark::Texture>("res/Textures/dirt.png");
		StoneTex = std::make_unique<Dark::Texture>("res/Textures/stone.png");
		GrassTex = std::make_unique<Dark::Texture>("res/Textures/grass_block_top.png");

		if (xAxis && !zAxis) {
			for (int i{}; i < nChunks; i++) {
				m_chunks.push_back(std::make_unique<Chunk>(static_cast<float>(i), 0.0f, 0.0f));
			}
		}

		else if (!xAxis && zAxis) {
			for (int i{}; i < nChunks; i++) {
				m_chunks.push_back(std::make_unique < Chunk>(0.0f, 0.0f, static_cast<float>(i)));
			}
		}

		else if (xAxis && zAxis) {
			for (int i{}; i < nChunks; i++) {
				for (int j{}; j < nChunks; j++) {
					m_chunks.push_back(std::make_unique<Chunk>(static_cast<float>(i), 0.0f, static_cast<float>(j)));
				}
			}
		} 

		else {
			for (int i{}; i < nChunks; i++) {
				m_chunks.push_back(std::make_unique < Chunk>(0.0f, static_cast<float>(i), 0.0f));
			}
		}

		m_vao = std::make_unique<Dark::VertexArray>();
		m_vbl = std::make_unique<Dark::VertexBufferLayout>();
		m_shader = std::make_unique<Dark::Shader>("res/Shader/shader.glsl");

		BuildBatchMesh();

	}

	void ChunkBatch::BuildBatchMesh() {

		std::vector<Vertex> vertices{};
		std::vector<uint32_t> indices{};
		int vertexOffset{};

		for (std::unique_ptr<Chunk>& c : m_chunks) {
			c->BuildMesh(vertices, indices, vertexOffset);
		}

		m_vbo = std::make_unique<Dark::VertexBuffer>(sizeof(Dark::Vertex) * vertices.size(), &vertices[0].position.x);
		m_ebo = std::make_unique<Dark::ElementBuffer>(indices.size(), indices.data());
		m_vbl->PushBack<float>(3); //position layout
		m_vbl->PushBack<float>(2); //uv layout
		m_vbl->PushBack<float>(1);; //tex id layout
		m_vao->AddBuffer(*(m_vbo), *(m_vbl));
	}

	void ChunkBatch::Render() {
		m_shader->Bind();

		m_shader->SetUniform1i("u_dirtTex", 0);
		m_shader->SetUniform1i("u_stoneTex", 1);
		m_shader->SetUniform1i("u_grassTex", 2);

		DirtTex->Bind(0);
		StoneTex->Bind(1);
		GrassTex->Bind(2);

		glm::mat4 mvp{ Renderer::getProjMat() * Camera::GetLookAtMat() };
		m_shader->SetUnformMatrix4f("u_MVP", mvp);

		Renderer::DrawElements(*(m_vao), *(m_ebo), *(m_shader));
	}

}