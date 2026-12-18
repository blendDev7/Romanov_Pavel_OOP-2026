#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H

#include <conio.h>
#include <string>
#include <map>
#include "KeyWords.h"

using namespace std;

enum class GameCommand {
	None,
	MoveUp,
	MoveDown,
	MoveLeft,
	MoveRight,
	UseAbility,
	EndTurn,
	SaveGame,
	LoadGame,
	Restart,
	ConfigureField,
	OpenSettings,
	ViewMode0,
	ViewMode1,
	ViewMode2,
	ViewMode3,
	BackOrExit
};

class InputSystem {
	map<wint_t, GameCommand> key_map;
	map<GameCommand, char> cmd_labels;
	bool config_warning = false;

	void bindChar(char en, wint_t ru_up, wint_t ru_low, GameCommand cmd);
	void setDefaultBindings();
	bool parseCommandName(const string& name, GameCommand& out) const;

public:
	explicit InputSystem(const string& filename = "controls.txt") {
		loadConfig(filename);
	}

	bool hasConfigWarning() const { return config_warning; }
	void clearConfigWarning() { config_warning = false; }

	void loadConfig(const string& filename = "controls.txt");

	wint_t readRawKey() const { return _getwch(); }

	GameCommand readCommand() const;
	char getKeyLabel(GameCommand cmd) const;
};

#endif
