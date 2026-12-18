#include <iostream>

#include "Robot.h"
#include "Field.h"
#include "FarHit.h"
#include "KeyWords.h"
#include "Burning.h"

using namespace std;

bool FarHit::isExecutable() const {
	return (field->getDistance(caster.posX(), caster.posY(), target_x, target_y) <= radius && 
		caster.getEnergy() >= cost && field->getCellType(target_y, target_x) == KeyWords::CELL_ROBOT && 
		field->getRobot(target_y, target_x)->isFriend() != caster.isFriend());
}
bool FarHit::execute() {
	caster.applyStatus(make_unique<Burning>(&caster, 1));

	Robot& opponent = *field->getRobot(target_y, target_x);
	opponent.setDamage(damage);
	return KeyWords::COMPLETED_MOVE;
}