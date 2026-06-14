#pragma once

namespace Dark {

	class Texture {

	private:
		uint32_t m_RendererID{};

		std::string filePath{};

		int m_Width{}, m_Height{}, m_BPP{};

	public:

		Texture(const std::string& FP);
		~Texture();

		void Bind(uint32_t texLoc = 0);
		void UnBind();

	private:

		unsigned char* ParseFile();

	};


}
