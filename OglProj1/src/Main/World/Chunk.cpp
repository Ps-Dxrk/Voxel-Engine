#include "pch.h"
#include "Chunk.h"

#include "Main/CoreApp/Renderer.h"

#include "VoxelData.h"

#include "Camera.h"

namespace Dark {

	Chunk::Chunk(float cx, float cy, float cz)
		: m_chunkX(cx), m_chunkY(cy), m_chunkZ(cz) {

		m_blocks.resize(4096);

		//opengl stuff
		m_vao = std::make_unique<Dark::VertexArray>();
		m_vbl = std::make_unique<Dark::VertexBufferLayout>();
		m_shader = std::make_unique<Dark::Shader>("res//Shader/shader.glsl");

		GenTerrain();
		BuildMesh();

	}

	void Chunk::GenTerrain() {

		for (int y{}; y < 16; y++) {

			for (int z{}; z < 16; z++) {

				for (int x{}; x < 16; x++) {

					int index{ x + (z * 16) + (y * 256) };

					if (y % 2 == 0) m_blocks[index] = BlockType::GRASS;
					else m_blocks[index] = BlockType::STONE;

				}
			}
		}
	
	}

	void Chunk::BuildMesh() {

		std::vector<Dark::Vertex> vertices{};
		std::vector<uint32_t> indices{};

		int vertexOffset{};

		for (int y{0}; y < 16; y++) {

			for (int z{0}; z < 16; z++) {

				for (int x{0}; x < 16; x++) {

					int index{ x + (z * 16) + (y * 256) };

					if (m_blocks[index] == BlockType::AIR) continue;

					glm::vec3 color{};

					if (m_blocks[index] == BlockType::STONE) color = { 0.4f, 0.4f, 0.4f };
					else if (m_blocks[index] == BlockType::GRASS) color = { 0.05f, 0.8f, 0.1f };
					else color = { 1.0f, 0.0f, 0.5f };

					glm::vec3 blockWorldPos{
						static_cast<float>((m_chunkX * 16) + x),
						static_cast<float>((m_chunkY * 16) + y),
						static_cast<float>((m_chunkZ * 16) + z)
					};

					for (int i{0}; i < 8; i++) {

						Vertex v;

						v.position = Dark::Cube::getVertexCoords().at(i) + blockWorldPos;
						v.color = color;

						vertices.push_back(v);

					}

					for (int i{0}; i < 36; i++) {

						indices.push_back(Cube::getIndices()[i] + vertexOffset);

					}
					vertexOffset += Cube::getVertexCoords().size();

				}
			}
		}

		m_vbo = std::make_unique<Dark::VertexBuffer>(sizeof(Dark::Vertex) * vertices.size(), &vertices[0].position.x);
		m_ebo = std::make_unique<Dark::ElementBuffer>(indices.size(), indices.data());
		m_vbl->PushBack<float>(3); //position layout
		m_vbl->PushBack<float>(3); //color layout
		m_vao->AddBuffer(*(m_vbo), *(m_vbl));
	}

	void Chunk::Render() {

		m_shader->Bind();

		glm::mat4 mvp{ Renderer::getProjMat() * Camera::GetLookAtMat()};
		m_shader->SetUnformMatrix4f("u_MVP", mvp);

		Renderer::DrawElements(*(m_vao), *(m_ebo), *(m_shader));

	}

}