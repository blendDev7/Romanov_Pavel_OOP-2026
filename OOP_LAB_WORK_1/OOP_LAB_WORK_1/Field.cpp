#include <iostream>
#include "Cell.h"
#include "Field.h"
#include "Robot.h"
#include "Factory.h"
#include "KeyWords.h"
#include "Status.h"

Field::Field(unsigned _width, unsigned _height) {
	if (_width > 100) width = 100; else if (_width < 5) width = 5; else width = _width;
	if (_height > 100) height = 100; else if (_height < 5) height = 5; else height = _height;

	config = new Cell * [height];
	for (unsigned i = 0; i < height; i++) {
		config[i] = new Cell[width];
	}
}

unsigned Field::getWidth() { return width; }
unsigned Field::getHeight() { return height; }

unsigned char Field::getPassibility(unsigned i, unsigned j) const {
	if (i >= height || j >= width) return 6;
	return config[i][j].getPassibility();
}
bool Field::isConstVisible(unsigned i, unsigned j) const {
	if (i >= height || j >= width) return false;
	return config[i][j].isConstVisible();
}
Robot* Field::getRobot(unsigned i, unsigned j) const {
	if (i >= height || j >= width) return nullptr;
	return config[i][j].getRobot();
}
Factory* Field::getFactory(unsigned i, unsigned j) const {
	if (i >= height || j >= width) return nullptr;
	return config[i][j].getFactory();
}
unsigned char Field::getCellType(unsigned i, unsigned j) const {
	if (i >= height || j >= width) return 0;
	return config[i][j].getType();
}
vector<unique_ptr<Status>>& Field::getCellStatuses(unsigned i, unsigned j) const {
	return config[i][j].getStatuses();
}

bool Field::setPassibility(unsigned char _passibility, unsigned i, unsigned j) {
	if (i >= height || j >= width) return false;
	config[i][j].setPassibility(_passibility);
	return true;
}
bool Field::setConstVisibility(bool _is_const_visible, unsigned i, unsigned j) {
	if (i >= height || j >= width) return false;
	config[i][j].setConstVisible(_is_const_visible);
	return true;
}
bool Field::setRobot(Robot* robot, unsigned i, unsigned j) {
	if (i >= height || j >= width) return false;
	config[i][j].setRobot(robot);
	return true;
}
bool Field::setFactory(Factory* factory, unsigned i, unsigned j) {
	if (i >= height - 1 || j >= width - 1) return false;
	config[i][j].setFactory(factory);
	return true;
}
bool Field::setCellType(unsigned char _type, unsigned i, unsigned j) {
	if (i >= height || j >= width) return false;
	config[i][j].setType(_type);
	return true;
}
void Field::setCellStatus(unique_ptr<Status> status, unsigned i, unsigned j) {
	if (i >= height || j >= width) return;
	config[i][j].addStatus(move(status)); return;
}

Field::~Field() {
	for (unsigned i = 0; i < height; i++) {
		for (unsigned j = 0; j < width; j++) {
			if (config[i][j].getType() == KeyWords::CELL_ROBOT) delete config[i][j].getRobot();
			else if (config[i][j].getType() == KeyWords::CELL_FACTORY_TL) delete config[i][j].getFactory();
		}
	}
	for (unsigned i = 0; i < height; i++) {
		delete[] config[i];
	}
	delete[] config;
}

unsigned Field::getDistance(unsigned x_1, unsigned y_1, unsigned x_2, unsigned y_2) const {
	unsigned x_dist = x_1 > x_2 ? x_1 - x_2 : x_2 - x_1;
	unsigned y_dist = y_1 > y_2 ? y_1 - y_2 : y_2 - y_1;
	return x_dist + y_dist;
}

void Field::removeStatus(size_t index, unsigned i, unsigned j) { config[i][j].removeStatus(index);return; }