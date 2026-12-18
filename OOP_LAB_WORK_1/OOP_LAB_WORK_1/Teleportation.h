#ifndef TELEPORTATION_H
#define TELEPORTATION_H

#include <iostream>
#include "Ability.h"
#include "KeyWords.h"

class Robot;
class Field;

class Teleportation : public Ability {
	Robot& caster;
	Field* const& field;
	const unsigned& target_x;
	const unsigned& target_y;

	unsigned cost = 5;
	unsigned radius = 5;

public:
	Teleportation(Robot& _caster, Field* const& _field, const unsigned& _tx, const unsigned& _ty)
		: caster(_caster), field(_field), target_x(_tx), target_y(_ty) {}

	AbilityType getType() const override { return AbilityType::Teleportation; }
	unsigned getCost() const override { return cost; }
	unsigned getPower() const override { return 0; }
	unsigned getRadius() const override { return radius; }
	bool needsTarget() const override { return true; }

	bool isExecutable() const override;
	bool execute() override;
	void upgrade() override { if (cost > 1) { cost--; } level++; }
};

#endif