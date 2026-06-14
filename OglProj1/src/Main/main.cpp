#include "pch.h"

#include "CoreApp/Application.h"

int main() {

	Dark::Application* app{ Dark::CreateApplication() };
	app->Run();
	delete app;

	return 0;
}