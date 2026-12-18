#ifndef STATUS_H
#define STATUS_H

#include <iostream>
#include "KeyWords.h"

class Robot;

class Status {
protected:
	Robot* target = nullptr;

public:
	explicit Status(Robot* _target = nullptr) : target(_target) {}
	virtual ~Status() = default;

	void setTarget(Robot * _target) { target = _target; }

	virtual StatusType getType() const = 0;
	virtual unsigned getValue() const = 0;
	virtual bool isTriggerOnTurn() const = 0;

	virtual void extend() = 0;
	virtual unsigned execute() = 0;
};

#endif