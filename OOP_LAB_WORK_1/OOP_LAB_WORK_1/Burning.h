#ifndef BURNING_H
#define BURNING_H

#include <iostream>
#include "Status.h"
#include "KeyWords.h"
#include "Robot.h"

class Burning : public Status {
	unsigned damage = 1;
	unsigned steps;
	unsigned base_steps;

public:
	explicit Burning(Robot* _target = nullptr, unsigned _steps = 1)
		: Status(_target), steps(_steps), base_steps(_steps) {}

	StatusType getType() const override { return StatusType::Burning; }
	unsigned getValue() const override { return steps; }
	bool isTriggerOnTurn() const override { return true; }

	void extend() override { steps += base_steps; }
	unsigned execute() override {
		if (!target) return KeyWords::DEFAULT;
		unsigned retVal = KeyWords::DEFAULT;
		if (target->setDamage(damage) == KeyWords::INTERACT_KILL) {
			retVal = KeyWords::INTERACT_KILL;
		}
		steps--;
		if (steps == 0) target->removeStatus(StatusType::Burning);
		return retVal;
	}
};

#endif