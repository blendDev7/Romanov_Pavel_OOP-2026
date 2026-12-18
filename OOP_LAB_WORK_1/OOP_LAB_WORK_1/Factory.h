#ifndef FACTORY_H
#define FACTORY_H

class Factory {
	unsigned interval;
	unsigned iteration = 0;
	unsigned pos_x;
	unsigned pos_y;
public:
	Factory(unsigned _x, unsigned _y, unsigned _interval = 3) : interval{ _interval }, pos_x(_x), pos_y(_y) {}
	unsigned getInterval();
	unsigned getIteration();
	unsigned posX();
	unsigned posY();
	void setInterval(unsigned _interval);
	void setIteration(unsigned _iteration);
	bool nextIteration();	
	void setPosition(unsigned x, unsigned y);
};

#endif