#include "pch.h"
#include "Chunk.h"

#include "VoxelData.h"

#include "Camera.h"

namespace Dark {

	Chunk::Chunk(float cx, float cy, float cz)
		: m_chunkX(cx), m_chunkY(cy), m_chunkZ(cz) {

		m_blocks.resize(16 * 128 * 16);

		GenTerrain();

	}

	void Chunk::GenTerrain() {

		for (int y{}; y < 128; y++) {

			for (int z{}; z < 16; z++) {

				for (int x{}; x < 16; x++) {

					int index{ x + (z * 16) + (y * 256) };

					std::random_device rd{};
					std::mt19937 generator{ rd() };
					std::uniform_int_distribution<int> range(1, static_cast<uint8_t>(BlockType::STONE));

					m_blocks.at(index) = static_cast<BlockType>(range(generator));

				}
			}
		}
	
	}

	void Chunk::PushFaceVertex(Dark::Cube::Face face, float texID, const glm::vec3& blockWorldPos,
		std::vector<Vertex>& vertices, std::vector<uint32_t>& indices, int& vertexOffset) {

		for (int i{ 0 }; i < 4; i++) {

			Vertex v{};

			v.position = Dark::Cube::getFaceVertexCoords(face, i) + blockWorldPos;
			v.uv = Dark::Cube::getFaceUVCoords(face, i);
			v.texID = texID;

			vertices.push_back(v);

		}

		for (int i{ 0 }; i < 6; i++) {
			indices.push_back(Cube::getIndices().at(i) + vertexOffset);
		}

		vertexOffset += 4;

	}

	void Chunk::BuildMesh(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices, int& vertexOffset) {

		for (int y{0}; y < 128; y++) {

			for (int z{0}; z < 16; z++) {

				for (int x{0}; x < 16; x++) {

					int index{ x + (z * 16) + (y * 256) };

					if (m_blocks.at(index) == BlockType::AIR) continue;

					float texID{};

					if (m_blocks.at(index) == BlockType::STONE) texID = 1.0f;
					else if (m_blocks.at(index) == BlockType::GRASS) texID = 2.0f;
					

					glm::vec3 blockWorldPos{
						static_cast<float>((m_chunkX * 16) + x),
						static_cast<float>((m_chunkY * 128) + y),
						static_cast<float>((m_chunkZ * 16) + z)
					};

					for (int face{0}; face < 6; face++) {

						const glm::ivec3& faceDir{ Cube::getVertexNormals().at(face) };

						int nx{ faceDir.x + x };
						int ny{ faceDir.y + y };
						int nz{ faceDir.z + z };

						if (nx < 0 || nx > 15 || ny < 0 || ny > 127 || nz < 0 || nz > 15) {
							PushFaceVertex(static_cast<Cube::Face>(face), texID, blockWorldPos, vertices, indices, vertexOffset);
							continue;
						}

						int nIndex{ nx + (nz * 16) + (ny * 256) };

						if (m_blocks.at(nIndex) == BlockType::AIR) {
							PushFaceVertex(static_cast<Cube::Face>(face), texID, blockWorldPos, vertices, indices, vertexOffset);
						}

					}

				}

			}

		}

	}
}