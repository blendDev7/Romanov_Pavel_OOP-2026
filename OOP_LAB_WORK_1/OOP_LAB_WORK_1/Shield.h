#ifndef SHIELD_H
#define SHIELD_H

#include <iostream>
#include "Status.h"

class Robot;

class Shield : public Status {
	unsigned capacity;
	unsigned base_capacity;

public:
	explicit Shield(Robot* _target = nullptr, unsigned _capacity = 3)
		: Status(_target), capacity(_capacity), base_capacity(_capacity) {}

	StatusType getType() const override { return StatusType::Shield; }
	unsigned getValue() const override { return capacity; }
	bool isTriggerOnTurn() const override { return false; }

	void extend() override { capacity += base_capacity; }
	unsigned execute() override {
		if (!target) return KeyWords::DEFAULT;
		unsigned& damage = target->getIncomingDamageRef();
		if (capacity > damage) {
			capacity -= damage;
			damage = 0;
		}
		else {
			damage -= capacity;
			capacity = 0;
			target->removeStatus(StatusType::Shield);
		}
		return KeyWords::DEFAULT;
	}
};

#endif