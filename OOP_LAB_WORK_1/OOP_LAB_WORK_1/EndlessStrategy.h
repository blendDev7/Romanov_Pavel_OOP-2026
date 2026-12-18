#ifndef ENDLESS_STRATEGY_H
#define ENDLESS_STRATEGY_H

#include "GameSession.h"

class EndlessStrategy {
public:
	int getModeId() const { return 3; }
	bool hasNext(unsigned) const { return true; }
	void generate(GameSession& session, unsigned lvl) { session.generateRandomLevel(lvl); }
};

#endif