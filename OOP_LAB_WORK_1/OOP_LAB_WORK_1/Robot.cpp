#include "Robot.h"
#include "Ability.h"
#include "Status.h"

#include "HitAround.h"
#include "Healing.h"
#include "Teleportation.h"
#include "FarHit.h"

#include "SlowMotion.h"
#include "OverLoad.h"
#include "Burning.h"
#include "Shield.h"

using namespace std;

void Robot::addAbility(unique_ptr<Ability> ability) { abilities.push_back(move(ability)); }
void Robot::applyStatus(unique_ptr<Status> status) {
	int idx = getStatusIndex(status->getType());
	if (idx == -1) {
		status->setTarget(this);
		statuses.push_back(move(status));
	}
	else statuses[idx]->extend();
}

bool Robot::setHealthPoints(unsigned _health) {
	if (_health <= max_health) health_points = _health;
	else return false;
	return true;
}
bool Robot::setAttackPoints(signed _attack) {
	attack_points = _attack;
	return true;
}
bool Robot::setEnergy(unsigned _energy) {
	if (_energy <= max_energy) energy_amount = _energy;
	else return false;
	return true;
}
unsigned char Robot::setExpPoints(unsigned _exp) {
	if (_exp < upgrade_exp) current_exp = _exp;
	else if(rank <= max_rank){
		unsigned temp = rank;
		rank += _exp / upgrade_exp;

		current_exp = _exp % upgrade_exp;

		attack_points += _exp / upgrade_exp;
		energy_amount += _exp / upgrade_exp;
		max_energy += _exp / upgrade_exp;
		upgrade_exp += _exp / upgrade_exp;
		vision_radius += _exp / upgrade_exp;
		return temp != rank;
	}
	return 0;
}
void Robot::setFriendliness(bool _is_friend) { is_friend = _is_friend; return; }
void Robot::setPosition(unsigned _x, unsigned _y) { pos_x = _x; pos_y = _y; return; }
void Robot::setVisionRadius(unsigned _radius) { vision_radius = _radius; return; }
void Robot::setSpeed(unsigned char _speed) { speed = _speed; return; }
void Robot::setHealEnergy(unsigned _energy) { heal_energy = _energy; return; }
void Robot::setAttackEnergy(unsigned _energy) { attack_energy = _energy; return; }
void Robot::setMaxHealth(unsigned _health) { max_health = _health; return; }
void Robot::setHealPoints(unsigned _points) { heal_points = _points; return; }
void Robot::setMaxEnergy(unsigned _energy) { max_energy = _energy; return; }
void Robot::setUpgradeExp(unsigned _exp) { upgrade_exp = _exp; return; }
void Robot::setRank(unsigned _rank) { rank = _rank; return; }
void Robot::setMaxRank(unsigned _rank) { max_rank = _rank; return; }

unsigned Robot::getHealthPoints() const { return health_points; }
unsigned Robot::getMaxHealth() const { return max_health; }
unsigned Robot::getAttackPoints() const { return attack_points; }
unsigned Robot::getEnergy() const { return energy_amount; }
unsigned Robot::getMaxEnergy() const { return max_energy; }
unsigned Robot::getExpPoints() const { return current_exp; }
unsigned Robot::getUpgradeExp() const { return upgrade_exp; }
unsigned Robot::getRank() const { return rank; }
bool Robot::isFriend() const { return is_friend; }
unsigned Robot::posX() const { return pos_x; }
unsigned Robot::posY() const { return pos_y; }
unsigned Robot::getVisionRadius() const { return vision_radius; }
unsigned char Robot::getSpeed() const { return speed; }
unsigned Robot::getHealEnergy() const { return heal_energy; }
unsigned Robot::getAttackEnergy() const { return attack_energy; }
unsigned Robot::getHealPoints() const { return heal_points; }
unsigned Robot::getMaxRank() const { return max_rank; }

int Robot::getStatusIndex(StatusType type) const {
	for (size_t i = 0; i < statuses.size(); i++) {
		if (statuses[i]->getType() == type) return i;
	}
	return -1;
}

bool Robot::interact(Robot& robot) {
	if (robot.isFriend() == is_friend && energy_amount >= heal_energy) {
		energy_amount -= heal_energy;
		robot.setHealthPoints(robot.getHealthPoints() + heal_points > robot.getMaxHealth() ?
			robot.getMaxHealth() : robot.getHealthPoints() + heal_points);
	}
	else if (robot.isFriend() != is_friend && energy_amount >= attack_energy) {
		energy_amount -= attack_energy;
		return robot.setDamage(attack_points);
	}
	return KeyWords::DEFAULT;
}
bool Robot::setDamage(unsigned damage) {
	incoming_damage = damage;
	int shield_idx = getStatusIndex(StatusType::Shield);
	if (shield_idx != -1) {
		statuses[shield_idx]->execute();
	}
	health_points = health_points >= incoming_damage ? health_points - incoming_damage : 0;
	if (!health_points) return KeyWords::INTERACT_KILL;
	return KeyWords::DEFAULT;
}
void Robot::setHeal(unsigned power) {
	if (health_points + power > max_health) {
		applyStatus(make_unique<Shield>(this, health_points + power - max_health));
		health_points = max_health;
	}
	else health_points += power;
	return;
}
void Robot::removeStatus(StatusType type) {
	for (size_t i = 0; i < statuses.size(); i++) {
		if (statuses[i]->getType() == type) {
			statuses.erase(statuses.begin() + i);
			return;
		}
	}
}
bool Robot::canUseAbility(size_t index, unsigned x, unsigned y) const {
	if (index >= abilities.size()) return false;
	if (energy_amount < abilities[index]->getCost()) return false;
	ability_target_x = x;
	ability_target_y = y;
	return abilities[index]->isExecutable();
}
bool Robot::useAbility(size_t index, unsigned x, unsigned y) {
	if (!canUseAbility(index, x, y)) return false;
	energy_amount -= abilities[index]->getCost();

	int overload_idx = getStatusIndex(StatusType::OverLoad);
	if (overload_idx != -1) { statuses[overload_idx]->execute(); return false; }
	return abilities[index]->execute();
}