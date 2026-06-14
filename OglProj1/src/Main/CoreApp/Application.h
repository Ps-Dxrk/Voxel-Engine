#pragma once

#include "Window.h"

#include "Main/World/Chunk.h"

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
		std::vector<Chunk> chunks{};

	public:
		Application();
		~Application();

		void Run();

	};

	Application* CreateApplication();

}