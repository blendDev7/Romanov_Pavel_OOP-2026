#include <iostream>

#include "Robot.h"
#include "Field.h"
#include "HitAround.h"
#include "KeyWords.h"

#include "OverLoad.h"

using namespace std;

bool HitAround::execute() {
	caster.applyStatus(make_unique<OverLoad>(&caster));

	for (unsigned i = 0; i < field->getHeight(); i++) {
		for (unsigned j = 0; j < field->getWidth(); j++) {
			if (field->getDistance(caster.posX(), caster.posY(), j, i) <= radius && field->getCellType(i, j) == KeyWords::CELL_ROBOT) {
				Robot* opponent = field->getRobot(i, j);
				if (&caster != opponent && !opponent->isFriend()) opponent->setDamage(damage);
			}
		}
	}
	return KeyWords::COMPLETED_MOVE;
}