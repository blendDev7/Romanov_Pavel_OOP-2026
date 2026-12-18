#include "Cell.h"
#include "Status.h"

unsigned char Cell::getPassibility() const { return passibility; }
bool Cell::isConstVisible() const { return is_const_visible; }
unsigned char Cell::getType() const { return content_type; }
Robot* Cell::getRobot() const { return robot; }
Factory* Cell::getFactory() const { return factory; }

void Cell::setPassibility(unsigned char _passibility) { passibility = _passibility; return; }
void Cell::setConstVisible(bool _is_const_visible) { is_const_visible = _is_const_visible; return; }
void Cell::setType(unsigned char _type) { content_type = _type; return; }
void Cell::setRobot(Robot* _robot) { robot = _robot; return; }
void Cell::setFactory(Factory* _factory) { factory = _factory; return; }

void Cell::addStatus(unique_ptr<Status> status) { statuses.push_back(move(status)); }
void Cell::removeStatus(size_t index) {
	statuses.erase(statuses.begin() + index);
}