#ifndef APPLICATION_H
#define APPLICATION_H

#include "ConsoleView.h"
#include "InputSystem.h"
#include "SaveSystem.h"

class Application {
	ConsoleView view;
	InputSystem input;
    SaveSystem save_sys;

public:
	void run();
	int chooseDifficulty();
	void runLoadedGame();
};
    
#endif
