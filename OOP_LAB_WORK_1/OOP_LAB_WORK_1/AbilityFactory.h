#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H

#include <memory>
#include "Ability.h"
#include "Robot.h"
#include "Field.h"
#include "HitAround.h"
#include "FarHit.h"
#include "Healing.h"
#include "Teleportation.h"

using namespace std;

class AbilityFactory {
public:
	static unique_ptr<Ability> create(AbilityType type, Robot& caster, Field* const& field) {
		switch (type) {
		case AbilityType::HitAround:
			return make_unique<HitAround>(caster, field);
		case AbilityType::FarHit:
			return make_unique<FarHit>(caster, field, caster.getTargetXRef(), caster.getTargetYRef());
		case AbilityType::Healing:
			return make_unique<Healing>(caster);
		case AbilityType::Teleportation:
			return make_unique<Teleportation>(caster, field, caster.getTargetXRef(), caster.getTargetYRef());
		}
		return nullptr;
	}
};

#endif
