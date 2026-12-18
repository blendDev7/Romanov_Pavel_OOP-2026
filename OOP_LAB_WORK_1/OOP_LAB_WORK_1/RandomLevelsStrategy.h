#ifndef RANDOM_LEVELS_STRATEGY_H
#define RANDOM_LEVELS_STRATEGY_H

#include "GameSession.h"

template <unsigned MaxLevels>
class RandomLevelsStrategy {
public:
	int getModeId() const { return 2; }
	bool hasNext(unsigned lvl) const { return lvl < MaxLevels; }
	void generate(GameSession& session, unsigned lvl) { session.generateRandomLevel(lvl); }
};

#endif