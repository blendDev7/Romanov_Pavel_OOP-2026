#include <iostream>

#include "Robot.h"
#include "Field.h"
#include "Teleportation.h"
#include "KeyWords.h"

using namespace std;

bool Teleportation::isExecutable() const {
	if (caster.getStatusIndex(StatusType::SlowMotion) != -1) return false;
	if (field->getDistance(caster.posX(), caster.posY(), target_x, target_y) > radius) return false;

	return (field->getCellType(target_y, target_x) == KeyWords::CELL_EMPTY && 
		caster.getSpeed() >= field->getPassibility(target_y, target_x));
}
bool Teleportation::execute() {
	field->setRobot(&caster, target_y, target_x);
	field->setCellType(KeyWords::CELL_ROBOT, target_y, target_x);
	field->setRobot(nullptr, caster.posY(), caster.posX());
	field->setCellType(KeyWords::CELL_EMPTY, caster.posY(), caster.posX());
	caster.setPosition(target_x, target_y);
	caster.setSpeed(caster.getSpeed() - field->getPassibility(target_y, target_x));

	if (!field->getCellStatuses(target_y, target_x).empty()) {
		size_t rand_index = rand() % field->getCellStatuses(target_y, target_x).size();
		caster.applyStatus(move(field->getCellStatuses(target_y, target_x)[rand_index]));
		field->removeStatus(rand_index, target_y, target_x);
	}
	return KeyWords::DEFAULT;
}