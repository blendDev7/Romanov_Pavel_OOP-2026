#include <iostream>

#include "Robot.h"
#include "Field.h"
#include "Healing.h"
#include "KeyWords.h"

#include "Status.h"
#include "Shield.h"

bool Healing::execute() {
	caster.setHeal(power);
	return KeyWords::DEFAULT;
}