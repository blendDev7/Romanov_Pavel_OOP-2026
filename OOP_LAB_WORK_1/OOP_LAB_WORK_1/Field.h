#ifndef FIELD_H
#define FIELD_H

class Cell;
class Robot;
class Factory;

#include "Status.h"
#include "vector"

using namespace std;

class Field {
	unsigned width;
	unsigned height;

	Cell** config;

public:
	Field(unsigned _width, unsigned _height);

	unsigned getWidth();
	unsigned getHeight();

	unsigned char getPassibility(unsigned i, unsigned j) const;
	bool isConstVisible(unsigned i, unsigned j) const;
	Robot* getRobot(unsigned i, unsigned j) const;
	Factory* getFactory(unsigned i, unsigned j) const;
	unsigned char getCellType(unsigned i, unsigned j) const;
	vector<unique_ptr<Status>>& getCellStatuses(unsigned i, unsigned j) const;

	bool setPassibility(unsigned char _passibility, unsigned i, unsigned j);
	bool setConstVisibility(bool _is_const_visible, unsigned i, unsigned j);
	bool setRobot(Robot* content, unsigned i, unsigned j);
	bool setFactory(Factory* factory, unsigned i, unsigned j);
	bool setCellType(unsigned char _type, unsigned i, unsigned j);
	void setCellStatus(unique_ptr<Status> status, unsigned i, unsigned j);

	unsigned getDistance(unsigned x_1, unsigned y_1, unsigned x_2, unsigned y_2) const;
	void removeStatus(size_t index, unsigned i, unsigned j);

	~Field();
};
#endif