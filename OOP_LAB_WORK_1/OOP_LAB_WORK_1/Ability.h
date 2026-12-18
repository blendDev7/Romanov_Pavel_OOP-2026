#ifndef ABILITY_H
#define ABILITY_H

#include <iostream>
#include "KeyWords.h"

class Robot;
class Field;

class Ability {
protected:
	unsigned level = 1;
public:
	virtual ~Ability() = default;

	virtual AbilityType getType() const = 0;
	virtual unsigned getCost() const = 0;
	virtual unsigned getPower() const = 0;
	virtual unsigned getRadius() const = 0;
	virtual unsigned getLevel() const { return level; }
	virtual bool needsTarget() const = 0;

	virtual bool isExecutable() const = 0;
	virtual bool execute() = 0;
	virtual void upgrade() = 0;
};

#endif