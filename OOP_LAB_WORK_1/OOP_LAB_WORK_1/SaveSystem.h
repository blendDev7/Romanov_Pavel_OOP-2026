#ifndef SAVE_SYSTEM_H
#define SAVE_SYSTEM_H

#include <string>
#include <fstream>

#include "GameSession.h"

using namespace std;

class SaveSystem {
	string filename;

	void writeRobot(ofstream& out, Robot& r) const;
	bool readRobot(ifstream& in, Robot& r, int w, int h, Field* const& field_ref) const;
	void cleanup(Field* new_field, Robot* new_player) const;
public:
	explicit SaveSystem(const string& _filename = "savegame.txt") : filename(_filename) {}

	int peekMode() const;
	bool save(GameSession& session) const;
	bool load(GameSession& session, bool apply = true) const;
};

#endif