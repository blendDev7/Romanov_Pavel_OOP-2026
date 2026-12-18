#ifndef FAR_HIT_H
#define FAR_HIT_H

#include <iostream>
#include "Ability.h"
#include "KeyWords.h"

class Robot;
class Field;

class FarHit : public Ability {
	Robot& caster;
	Field* const& field;
	const unsigned& target_x;
	const unsigned& target_y;

	unsigned cost = 5;
	unsigned damage = 2;
	unsigned radius = 3;

public:
	FarHit(Robot& _caster, Field* const& _field, const unsigned& _tx, const unsigned& _ty)
		: caster(_caster), field(_field), target_x(_tx), target_y(_ty) {}

	AbilityType getType() const override { return AbilityType::FarHit; }
	unsigned getCost() const override { return cost; }
	unsigned getPower() const override { return damage; }
	unsigned getRadius() const override { return radius; }
	bool needsTarget() const override { return true; }

	bool isExecutable() const override;
	bool execute() override;
	void upgrade() override { damage++; level++; }
};

#endif