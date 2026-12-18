#ifndef SLOW_MOTION_H
#define SLOW_MOTION_H

#include <iostream>
#include "Status.h"

class Robot;

class SlowMotion : public Status {
	unsigned steps;
	unsigned base_steps;

public:
	explicit SlowMotion(Robot* _target = nullptr, unsigned _steps = 2)
		: Status(_target), steps(_steps), base_steps(_steps) {}

	StatusType getType() const override { return StatusType::SlowMotion; }
	unsigned getValue() const override { return steps; }
	bool isTriggerOnTurn() const override { return true; }

	void extend() override { steps += base_steps; }
	unsigned execute() override {
		if (!target) return KeyWords::DEFAULT;
		steps--;
		if (steps == 0) target->removeStatus(StatusType::SlowMotion);
		return KeyWords::DEFAULT;
	}
};

#endif