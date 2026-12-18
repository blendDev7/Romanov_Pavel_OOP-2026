#ifndef FIXED_LEVELS_STRATEGY_H
#define FIXED_LEVELS_STRATEGY_H

#include <string>
#include "GameSession.h"

using namespace std;

class FixedLevelsStrategy {
	string file;
	unsigned total = 0;

	bool validateFile(unsigned& out_total) const;

public:
	explicit FixedLevelsStrategy(const string& _file = "levels.txt");

	int getModeId() const { return 1; }
	bool hasNext(unsigned lvl) const { return lvl < total; }

	void generate(GameSession& session, unsigned lvl);
};

#endif