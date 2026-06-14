#include "pch.h"
#include "Application.h"

#include "Log.h"

#include "Main/Error.h"

#include "Renderer.h"

#include "Main/World/VoxelData.h"

#include "Main/OpenGL/VertexArray.h"
#include "Main/OpenGL/VertexBuffer.h"
#include "Main/OpenGL/ElementBuffer.h"
#include "Main/OpenGL/Shader/Shader.h"

#include "Main/World/ChunkBatch.h"

#include "EventSys/InputEvent.h"

#include "Main/World/Camera.h"

#include "GLFW/glfw3.h"

namespace Dark {
	
	Application::Application() {

		//intializing loggin lib
		Log::Init();
		CORE_LOG_INFO("SPD Log Initialized!");

		CORE_LOG_INFO("Application Initialized!");

		//Window
		m_Window = Window::InitWindow("Voxel Engine", 960, 540, true);
		ASSERT(m_Window != NULL);

		//Renderer Init
		Renderer::Init(m_Window);

		//Camera
		camera = std::make_unique<Dark::Camera>(0.0f, 0.0f, 1.0f, 0.1f, 0.1f);

		//chunk
		chunkBatch = std::make_unique<ChunkBatch>(5, true, true);
	}

	Application::~Application() {

		//Destroying Window
		Window::DestroyWindow(m_Window);

	}

	void Application::Run() {

		while (!m_Window->CheckClose()) {

			Renderer::Clear({ 0.529f, 0.808f, 0.980f, 1.0f });

			camera->OnUpdate();

			//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			chunkBatch->Render();
			//glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

			//Window SwapBuffers;
			m_Window->WinEvents();

		}
		
	}

	Application* Dark::CreateApplication() {

		return new Application();

	}

}