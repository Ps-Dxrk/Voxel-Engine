#include "pch.h"
#include "Renderer.h"

#include "glad/glad.h"

#include "Log.h"

namespace Dark {

	void Renderer::Init(Dark::Window* window) {
		CORE_LOG_WARN("Initializing Renderer!");
		CORE_LOG_INFO("Initialized Renderer!");

		Dark::Renderer::proj = glm::perspective(glm::radians(90.0f),
			static_cast<float>(window->GetWidth()) / window->GetHeight(),
			0.1f, 10000.0f);
	}

	void Renderer::Clear(Color color) {
		glClearColor(color.r, color.g, color.b, color.a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Renderer::DrawElements(const VertexArray& va, const ElementBuffer& eb, const Shader& shader) {
		va.Bind();
		eb.Bind();

		shader.Bind();

		glDrawElements(GL_TRIANGLES, eb.GetCount(), GL_UNSIGNED_INT, nullptr);
	}

}