#ifndef HIT_AROUND_H
#define HIT_AROUND_H

#include <iostream>
#include "Ability.h"
#include "KeyWords.h"

class Robot;
class Field;

class HitAround : public Ability {
	Robot& caster;
	Field* const& field;

	unsigned cost = 4;
	unsigned damage = 3;
	unsigned radius = 1;

public:
	HitAround(Robot& _caster, Field* const& _field)
		: caster(_caster), field(_field) {}

	AbilityType getType() const override { return AbilityType::HitAround; }
	unsigned getCost() const override { return cost; }
	unsigned getPower() const override { return damage; }
	unsigned getRadius() const override { return radius; }
	bool needsTarget() const override { return false; }

	bool isExecutable() const override { return true; }
	bool execute() override;
	void upgrade() override { radius++; level++; }
};

#endif