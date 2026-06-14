#pragma once

struct GLFWwindow;

namespace Dark {

	class Window
	{

	private:
		GLFWwindow* m_Window{};

		int m_Width{}, m_Height{};

	public:
		static Window* InitWindow(const std::string& title, int _w, int _h, bool _resize);
		static void DestroyWindow(Window*& win);

		inline int GetWidth() const { return m_Width; }
		inline int GetHeight() const { return m_Height; }

		inline const GLFWwindow* GetWindowPtr() const { return m_Window; }
		
		//Window Events
		bool CheckClose();
		void WinEvents();

	private:

		Window(const std::string& title, int _w, int _h, bool _reize);
		~Window();
	};

}
