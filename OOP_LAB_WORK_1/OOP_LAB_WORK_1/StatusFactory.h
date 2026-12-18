#ifndef STATUS_FACTORY_H
#define STATUS_FACTORY_H

#include <memory>
#include "Status.h"
#include "SlowMotion.h"
#include "OverLoad.h"
#include "Burning.h"
#include "Shield.h"

using namespace std;

class StatusFactory {
public:
	static unique_ptr<Status> create(StatusType type, Robot* target = nullptr, int val = -1) {
		switch (type) {
		case StatusType::SlowMotion:
			return make_unique<SlowMotion>(target, val > 0 ? val : 2);
		case StatusType::OverLoad:
			return make_unique<OverLoad>(target);
		case StatusType::Burning:
			return make_unique<Burning>(target, val > 0 ? val : 1);
		case StatusType::Shield:
			return make_unique<Shield>(target, val > 0 ? val : 3);
		}
		return nullptr;
	}
};

#endif
