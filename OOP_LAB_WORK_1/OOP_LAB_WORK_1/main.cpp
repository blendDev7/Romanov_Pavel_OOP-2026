#include <iostream>
#include <Windows.h>
#include <ctime>

#include "Application.h"

using namespace std;

int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	setlocale(LC_ALL, ".UTF8");
	srand(static_cast<unsigned int>(time(0)));

	Application app;
	app.run();
	return 0;
}