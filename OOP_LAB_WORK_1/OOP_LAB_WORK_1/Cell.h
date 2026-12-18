#ifndef CELL_H
#define CELL_H

class Robot;
class Factory;

#include <vector>
#include "Status.h"

using namespace std;

class Cell {
	unsigned char passibility;
	bool is_const_visible;
	unsigned char content_type;
	Robot* robot;
	Factory* factory;

	vector<unique_ptr<Status>> statuses;

public:
	Cell(unsigned char _passibility = 1, bool _is_const_visible = false) : passibility{ _passibility },
		is_const_visible{ _is_const_visible }, content_type(1), robot(nullptr), factory(nullptr) { }

	void addStatus(unique_ptr<Status> status);
	vector<unique_ptr<Status>>& getStatuses() { return statuses; }
	void removeStatus(size_t index);

	unsigned char getPassibility() const;
	bool isConstVisible() const;
	unsigned char getType() const;
	Robot* getRobot() const;
	Factory* getFactory() const;

	void setPassibility(unsigned char _passibility);
	void setConstVisible(bool _is_const_visible);
	void setType(unsigned char _type);
	void setRobot(Robot* _robot);
	void setFactory(Factory* _factory);
};

#endif