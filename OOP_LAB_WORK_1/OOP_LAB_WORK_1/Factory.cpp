#include <iostream>
#include "Factory.h"

unsigned Factory::getInterval() { return interval; }
unsigned Factory::getIteration() { return iteration; }
unsigned Factory::posX() { return pos_x; }
unsigned Factory::posY() { return pos_y; }

void Factory::setInterval(unsigned _interval) { interval = _interval; return; }
void Factory::setIteration(unsigned _iteration) { iteration = _iteration; return; }
bool Factory::nextIteration() {
	if (iteration == interval || iteration == 0) {
		iteration = 1;
		return true;
	}
	else iteration++;
	return false;
}
void Factory::setPosition(unsigned x, unsigned y) { pos_x = x; pos_y = y; return; }	