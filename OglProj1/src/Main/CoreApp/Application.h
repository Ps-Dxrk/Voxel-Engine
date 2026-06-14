#pragma once

#include "Window.h"

#include "Main/World/ChunkBatch.h"

#include "Main/World/Camera.h"

namespace Dark {

	class Camera;

	class Application
	{

	private:
		//application stuffs like winodw

		//Window
		Window* m_Window{};

		//camera
		std::unique_ptr<Dark::Camera> camera{};

		//chunks
		std::unique_ptr<ChunkBatch> chunkBatch{};

	public:
		Application();
		~Application();

		void Run();

	};

	Application* CreateApplication();

}