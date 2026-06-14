#pragma once

#include "Window.h"

#include "Main/OpenGL/VertexArray.h"
#include "Main/OpenGL/Shader/Shader.h"
#include "Main/OpenGL/VertexBuffer.h"
#include "Main/OpenGL/ElementBuffer.h"

struct Color {
	float r, g, b, a;
};

namespace Dark {

	struct Vertex {
		glm::vec3 position;
		glm::vec2 uv;
		float texID;
	};

	class Renderer {

		static inline glm::mat4 proj{};

	private:

	public:

		static void Init(Dark::Window* window);

		static void Clear(Color color);

		static void DrawElements(const VertexArray& va, const ElementBuffer& eb, const Shader& shader);

		inline static const glm::mat4& getProjMat() { return Renderer::proj; }
	};

}

