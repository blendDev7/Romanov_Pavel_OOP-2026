#ifndef OVER_LOAD_H
#define OVER_LOAD_H

#include <iostream>
#include "Status.h"

class Robot;

class OverLoad : public Status {
public:
	explicit OverLoad(Robot* _target = nullptr) : Status(_target) {}

	StatusType getType() const override { return StatusType::OverLoad; }
	unsigned getValue() const override { return 0; }
	bool isTriggerOnTurn() const override { return false; }

	void extend() override {}
	unsigned execute() override {
		if (target) target->removeStatus(StatusType::OverLoad);
		return KeyWords::DEFAULT;
	}
};

#endif