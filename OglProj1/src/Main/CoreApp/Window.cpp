#include "pch.h"
#include "Window.h"

#include "glad/glad.h"

#include "GLFW/glfw3.h"

#include "EventSys/InputEvent.h"

#include "Log.h"

namespace Dark {

	static void winResizeCallBack(GLFWwindow* win, int Width, int Height) {

		glViewport(0, 0, Width, Height);

	}

	static void winKeyCallBack(GLFWwindow* win, int key, int scancode, int action, int mod) {

		if (action == GLFW_PRESS) {
			Dark::Input::SetKeyPress(key, true);
		}
		else if (action == GLFW_RELEASE) {
			Dark::Input::SetKeyPress(key, false);
		}

	}

	static void winMouseCurPosCallBack(GLFWwindow* win, double xPos, double yPos) {

		Input::SetMouseCurPos(static_cast<float>(xPos), static_cast<float>(yPos));

	}

	Window::Window(const std::string& title, int _w, int _h, bool _resize)
		: m_Width(_w), m_Height(_h) {

		std::stringstream ss;
		ss << "GLFW Version: " << glfwGetVersionString();
		CORE_LOG_WARN(ss.str());

		CORE_LOG_WARN("Initializing Window!");

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		glfwWindowHint(GLFW_RESIZABLE, _resize ? GL_TRUE : GL_FALSE);
		m_Window = glfwCreateWindow(m_Width, m_Height, title.c_str(), nullptr, nullptr);

		if (m_Window) {
			CORE_LOG_WARN("Creating OpenGL Context!");
			glfwMakeContextCurrent(m_Window);
			CORE_LOG_INFO("OpenGl Context Version: 4.4");
		}

		if(m_Window) gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

		glViewport(0, 0, m_Width, m_Height);

		glEnable(GL_DEPTH_TEST);
	}
	Window::~Window() {
		CORE_LOG_WARN("Destroying Window!");

		glfwDestroyWindow(m_Window);

		CORE_LOG_WARN("Destroyed Window!");

		CORE_LOG_WARN("Deinitializing Glfw Library!");
		glfwTerminate();
		CORE_LOG_INFO("Deinitialized Glfw Library!");
	}

	bool Window::CheckClose() {
		return glfwWindowShouldClose(m_Window);
	}

	void Window::WinEvents() {

		if (Input::GetKeyPress(GLFW_KEY_LEFT_ALT)) glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		else if (Input::GetKeyPress(GLFW_KEY_RIGHT_ALT)) glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

		glfwSwapBuffers(m_Window);
		glfwPollEvents();
	}

	Window* Window::InitWindow(const std::string& title, int _w, int _h, bool _resize) {

		if (!glfwInit()) {
			CORE_LOG_ERROR("Couldn't Initialize Glfw Library!");
			return nullptr;
		}

		CORE_LOG_INFO("Initialized GLFW library!");

		Window* win{ new Window(title, _w, _h, _resize) };

		if (!win || !win->GetWindowPtr()) {
			CORE_LOG_ERROR("Failed To Create Window!");
			return nullptr;
		}
		CORE_LOG_INFO("Window Initiazlied!");

		glfwSetKeyCallback(const_cast<GLFWwindow*>(win->GetWindowPtr()), winKeyCallBack);
		CORE_LOG_INFO("Window Input Event: Key CallBack Set Successfully!");

		glfwSetCursorPosCallback(const_cast<GLFWwindow*>(win->GetWindowPtr()), winMouseCurPosCallBack);
		CORE_LOG_INFO("Window Input Event: CursorPos CallBack Set Successfully!");

		glfwSetWindowSizeCallback(const_cast<GLFWwindow*>(win->GetWindowPtr()), winResizeCallBack);

		return win;

	}

	void Window::DestroyWindow(Window*& win) {
		if (win) {
			delete win;
			win = nullptr;
		}

		return;
	}

}