#ifndef ROBOT_H
#define ROBOT_H

#include <iostream>
#include <vector>
#include <memory>
#include "Ability.h"
#include "Status.h"
#include "KeyWords.h"

class Field;

class Robot {
	unsigned pos_x, pos_y;
	bool is_friend;
	unsigned rank = 1;
	unsigned max_rank = 10;

	unsigned health_points = 10;
	unsigned heal_energy = 3;
	unsigned attack_energy = 3;
	unsigned max_health = 10;
	unsigned heal_points = 3;
	unsigned attack_points = 3;
	unsigned energy_amount = 5;
	unsigned max_energy = 5;
	unsigned current_exp = 0;
	unsigned upgrade_exp = 100;
	unsigned vision_radius = 5;
	unsigned char speed = 1;

	mutable unsigned ability_target_x = 0;
	mutable unsigned ability_target_y = 0;
	unsigned incoming_damage = 0;

	std::vector<std::unique_ptr<Ability>> abilities;
	std::vector<std::unique_ptr<Status>> statuses;

public:
	Robot(unsigned _pos_x, unsigned _pos_y, unsigned char _speed = 1, bool _is_friend = true, unsigned _heal = 3,
		unsigned _heal_energy = 3, unsigned _attack_energy = 3, unsigned _energy = 5, unsigned _health = 10) :
		pos_x{ _pos_x }, pos_y{ _pos_y }, speed{ _speed }, is_friend{ _is_friend }, heal_points{ _heal },
		heal_energy{ _heal_energy }, attack_energy{ _attack_energy }, energy_amount{ _energy }, health_points{ _health } {}
	~Robot() = default;

	void addAbility(std::unique_ptr<Ability> ability);
	std::vector<std::unique_ptr<Ability>>& getAbilities() { return abilities; }
	void applyStatus(std::unique_ptr<Status> status);
	std::vector<std::unique_ptr<Status>>& getStatuses() { return statuses; }
	void removeStatus(StatusType type);

	const unsigned& getTargetXRef() const { return ability_target_x; }
	const unsigned& getTargetYRef() const { return ability_target_y; }
	unsigned& getIncomingDamageRef() { return incoming_damage; }

	void clearStatuses() { statuses.clear(); }

	bool setHealthPoints(unsigned _health);
	bool setAttackPoints(signed _attack);
	bool setEnergy(unsigned _energy);
	unsigned char setExpPoints(unsigned _exp);
	void setFriendliness(bool _is_friend);
	void setPosition(unsigned _x, unsigned _y);
	void setVisionRadius(unsigned _radius);
	void setSpeed(unsigned char _speed);
	void setHealEnergy(unsigned _energy);
	void setAttackEnergy(unsigned _energy);
	void setMaxHealth(unsigned _health);
	void setHealPoints(unsigned _points);
	void setMaxEnergy(unsigned _energy);
	void setUpgradeExp(unsigned _exp);
	void setRank(unsigned _rank);
	void setMaxRank(unsigned _rank);

	unsigned getHealthPoints() const;
	unsigned getMaxHealth() const;
	unsigned getAttackPoints() const;
	unsigned getEnergy() const;
	unsigned getMaxEnergy() const;
	unsigned getExpPoints() const;
	unsigned getUpgradeExp() const;
	unsigned getRank() const;
	bool isFriend() const;
	unsigned posX() const;
	unsigned posY() const;
	unsigned getVisionRadius() const;
	unsigned char getSpeed() const;
	unsigned getHealEnergy() const;
	unsigned getAttackEnergy() const;
	unsigned getHealPoints() const;
	unsigned getMaxRank() const;

	int getStatusIndex(StatusType type) const;

	bool interact(Robot& robot);
	bool setDamage(unsigned damage);
	void setHeal(unsigned power);

	bool canUseAbility(size_t index, unsigned x, unsigned y) const;
	bool useAbility(size_t index, unsigned x = 0, unsigned y = 0);
};

#endif
