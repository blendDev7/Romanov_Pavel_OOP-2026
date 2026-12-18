#ifndef HEALING_H
#define HEALING_H

#include <iostream>
#include "Ability.h"
#include "KeyWords.h"

class Robot;
class Field;

class Healing : public Ability {
	Robot& caster;

	unsigned cost = 3;
	unsigned power = 2;

public:
	explicit Healing(Robot& _caster) : caster(_caster) {}

	AbilityType getType() const override { return AbilityType::Healing; }
	unsigned getCost() const override { return cost; }
	unsigned getPower() const override { return power; }
	unsigned getRadius() const override { return 0; }
	bool needsTarget() const override { return false; }

	bool isExecutable() const override { return true; }
	bool execute() override;
	void upgrade() override { power++; level++; }
};

#endif