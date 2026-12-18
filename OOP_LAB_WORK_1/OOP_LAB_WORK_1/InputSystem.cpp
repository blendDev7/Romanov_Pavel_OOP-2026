#include <fstream>
#include <set>
#include <cctype>
#include "InputSystem.h"

using namespace std;

void InputSystem::bindChar(char en, wint_t ru_up, wint_t ru_low, GameCommand cmd) {
	char upper_en = static_cast<char>(toupper(static_cast<unsigned char>(en)));
	key_map[upper_en] = cmd;
	key_map[tolower(static_cast<unsigned char>(en))] = cmd;
	key_map[ru_up] = cmd;
	key_map[ru_low] = cmd;
	cmd_labels[cmd] = upper_en;
}

void InputSystem::setDefaultBindings() {
	key_map.clear();
	cmd_labels.clear();
	key_map[KeyWords::KEY_ENTER] = GameCommand::EndTurn;
	key_map[KeyWords::KEY_ESC] = GameCommand::BackOrExit;

	bindChar('O', KeyWords::KEY_RUS_O, KeyWords::KEY_RUS_LITTLE_O, GameCommand::UseAbility);
	bindChar('L', KeyWords::KEY_RUS_L, KeyWords::KEY_RUS_LITTLE_L, GameCommand::SaveGame);
	bindChar('K', KeyWords::KEY_RUS_K, KeyWords::KEY_RUS_LITTLE_K, GameCommand::LoadGame);
	bindChar('R', KeyWords::KEY_RUS_R, KeyWords::KEY_RUS_LITTLE_R, GameCommand::Restart);
	bindChar('E', KeyWords::KEY_RUS_E, KeyWords::KEY_RUS_LITTLE_E, GameCommand::ConfigureField);
	bindChar('S', KeyWords::KEY_RUS_S, KeyWords::KEY_RUS_LITTLE_S, GameCommand::OpenSettings);
	bindChar('T', KeyWords::KEY_RUS_T, KeyWords::KEY_RUS_LITTLE_T, GameCommand::ViewMode0);
	bindChar('Y', KeyWords::KEY_RUS_Y, KeyWords::KEY_RUS_LITTLE_Y, GameCommand::ViewMode1);
	bindChar('U', KeyWords::KEY_RUS_U, KeyWords::KEY_RUS_LITTLE_U, GameCommand::ViewMode2);
	bindChar('I', KeyWords::KEY_RUS_I, KeyWords::KEY_RUS_LITTLE_I, GameCommand::ViewMode3);
}

bool InputSystem::parseCommandName(const string& name, GameCommand& out) const {
	if (name == "ABILITY") { out = GameCommand::UseAbility;	 return true; }
	if (name == "SAVE") { out = GameCommand::SaveGame;		 return true; }
	if (name == "LOAD") { out = GameCommand::LoadGame;		 return true; }
	if (name == "RESTART") { out = GameCommand::Restart;		 return true; }
	if (name == "CONFIG") { out = GameCommand::ConfigureField; return true; }
	if (name == "SETTINGS") { out = GameCommand::OpenSettings;	 return true; }
	if (name == "MODE0") { out = GameCommand::ViewMode0;		 return true; }
	if (name == "MODE1") { out = GameCommand::ViewMode1;		 return true; }
	if (name == "MODE2") { out = GameCommand::ViewMode2;		 return true; }
	if (name == "MODE3") { out = GameCommand::ViewMode3;		 return true; }
	return false;
}

void InputSystem::loadConfig(const string& filename) {
	ifstream in(filename);
	if (!in.is_open()) {
		ofstream out(filename);
		out << "ABILITY O\nSAVE L\nLOAD K\nRESTART R\nCONFIG E\nSETTINGS S\nMODE0 T\nMODE1 Y\nMODE2 U\nMODE3 I\n";
		out.close();
		setDefaultBindings();
		return;
	}

	map<wint_t, GameCommand> parsed_keys;
	map<GameCommand, char> parsed_labels;
	set<GameCommand> assigned_cmds;
	set<wint_t> used_keys;

	parsed_keys[KeyWords::KEY_ENTER] = GameCommand::EndTurn;
	parsed_keys[KeyWords::KEY_ESC] = GameCommand::BackOrExit;
	for (const auto& kv : parsed_keys) used_keys.insert(kv.first);

	string cmd_str, key_str;
	bool valid = true;
	const size_t expected_commands = 10;

	while (in >> cmd_str >> key_str) {
		GameCommand cmd;
		if (!parseCommandName(cmd_str, cmd) || key_str.size() != 1 || !isalpha(static_cast<unsigned char>(key_str[0]))) {
			valid = false;
			break;
		}
		wint_t up = toupper(static_cast<unsigned char>(key_str[0]));
		wint_t low = tolower(static_cast<unsigned char>(key_str[0]));

		if (assigned_cmds.count(cmd) || used_keys.count(up) || used_keys.count(low)) {
			valid = false;
			break;
		}
		assigned_cmds.insert(cmd);
		used_keys.insert(up);
		used_keys.insert(low);
		parsed_keys[up] = cmd;
		parsed_keys[low] = cmd;
		parsed_labels[cmd] = static_cast<char>(up);
	}

	if (!valid || assigned_cmds.size() != expected_commands || !in.eof()) {
		setDefaultBindings();
		config_warning = true;
		return;
	}

	key_map = move(parsed_keys);
	cmd_labels = move(parsed_labels);
	config_warning = false;
}

GameCommand InputSystem::readCommand() const {
	wint_t key = _getwch();
	if (key == 0 || key == 224) {
		switch (_getwch()) {
		case KeyWords::KEY_UP:    return GameCommand::MoveUp;
		case KeyWords::KEY_DOWN:  return GameCommand::MoveDown;
		case KeyWords::KEY_LEFT:  return GameCommand::MoveLeft;
		case KeyWords::KEY_RIGHT: return GameCommand::MoveRight;
		default:                  return GameCommand::None;
		}
	}
	auto it = key_map.find(key);
	return (it != key_map.end()) ? it->second : GameCommand::None;
}

char InputSystem::getKeyLabel(GameCommand cmd) const {
	auto it = cmd_labels.find(cmd);
	return (it != cmd_labels.end()) ? it->second : '?';
}