#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include <vector>

#include <fstream>
#include <string>

#include "GameSession.h"
#include "AbilityFactory.h"
#include "StatusFactory.h"

using namespace std;

GameSession::GameSession() {
	player = new Robot(player_spawn_x, player_spawn_y, default_speed, true);
	field = new Field(field_width, field_height);
}

void GameSession::restart() {
	field->setCellType(KeyWords::CELL_EMPTY, player->posY(), player->posX());
	player_spawn_x = player_spawn_x < field_width ? player_spawn_x : field_width - 1;
	player_spawn_y = player_spawn_y < field_height ? player_spawn_y : field_height - 1;

	if (game_code == KeyWords::LEVEL_LOSE || game_code == KeyWords::LIMIT_GAME_REACHED) {
		delete player;
		player = new Robot(player_spawn_x, player_spawn_y, default_speed, true, interact_heal, heal_energy, damage_energy);
		current_level = 1;
	}
	else {
		player->setEnergy(player->getMaxEnergy());
		player->setHealthPoints(player->getMaxHealth());
		player->setPosition(player_spawn_x, player_spawn_y);
		player->setHealPoints(interact_heal);
		player->setHealEnergy(heal_energy);
		player->setAttackEnergy(damage_energy);
		player->setSpeed(default_speed);
	}

	delete field;

	field = new Field(field_width, field_height);
	field->setRobot(player, player->posY(), player->posX());
	field->setCellType(KeyWords::CELL_ROBOT, player->posY(), player->posX());

	game_code = KeyWords::DEFAULT;
	ability_used_this_turn = false;
}

struct coordinates { unsigned x, y; };

void GameSession::handleRobotDeath(Robot& robot, unsigned i, unsigned j) {
	if (&robot == player) {
		game_code = KeyWords::LEVEL_LOSE;
		return;
	}

	delete (&robot);
	field->setRobot(nullptr, i, j);
	field->setCellType(KeyWords::CELL_EMPTY, i, j);

	for (unsigned k = 0; k < field->getHeight(); k++) {
		for (unsigned l = 0; l < field->getWidth(); l++) {
			if (field->getCellType(k, l) == KeyWords::CELL_ROBOT && !field->getRobot(k, l)->isFriend()) {
				return;
			}
		}
	}
	game_code = KeyWords::LEVEL_WIN;
}

bool GameSession::tryDoMove(Robot& robot, char dir) {
	bool retFlag = KeyWords::DEFAULT;
	if (robot.getStatusIndex(StatusType::SlowMotion) == -1) {
		unsigned i = robot.posY(), j = robot.posX();
		switch (dir) {
		case KeyWords::DIR_UP:    i = robot.posY() - 1; j = robot.posX();	   break;
		case KeyWords::DIR_DOWN:  i = robot.posY() + 1; j = robot.posX();	   break;
		case KeyWords::DIR_LEFT:  i = robot.posY();		j = robot.posX() - 1;  break;
		case KeyWords::DIR_RIGHT: i = robot.posY();		j = robot.posX() + 1;  break;
		}

		unsigned char speed = robot.getSpeed();
		if (field->getCellType(i, j) == KeyWords::CELL_EMPTY && field->getPassibility(i, j) <= speed && field->setRobot(&robot, i, j)) {
			field->setCellType(KeyWords::CELL_ROBOT, i, j);
			field->setRobot(nullptr, robot.posY(), robot.posX());
			field->setCellType(KeyWords::CELL_EMPTY, robot.posY(), robot.posX());
			robot.setPosition(j, i);
			speed -= field->getPassibility(i, j);
			robot.setSpeed(speed);

			if (!field->getCellStatuses(i, j).empty()) {
				size_t rand_index = rand() % field->getCellStatuses(i, j).size();
				robot.applyStatus(move(field->getCellStatuses(i, j)[rand_index]));
				field->removeStatus(rand_index, i, j);
			}
		}
		else if (field->getCellType(i, j) == KeyWords::CELL_ROBOT && robot.getEnergy() >= robot.getAttackEnergy()) {
			Robot& opponent = *field->getRobot(i, j);
			if (robot.interact(opponent) == KeyWords::INTERACT_KILL) {
				if (robot.setExpPoints(robot.getExpPoints() + kill_xp) && &robot == player) retFlag = KeyWords::MOVE_UPGRADE;
				handleRobotDeath(opponent, i, j);
			}
			else if (robot.isFriend() != opponent.isFriend() && robot.setExpPoints(robot.getExpPoints() + injure_xp) && &robot == player) {
				retFlag = KeyWords::MOVE_UPGRADE;
			}
		}
	}
	return retFlag;
}

void GameSession::moveBots() {
	for (unsigned k = 0; k < 4; k++) {
		vector<coordinates> skip_ij;
		for (unsigned i = 0; i < field->getHeight(); i++) {
			for (unsigned j = 0; j < field->getWidth(); j++) {
				bool need_skip = false;
				for (const auto& coord : skip_ij) {
					if (i == coord.y && j == coord.x) {
						need_skip = true; break;
					}
				}
				if (!need_skip && field->getCellType(i, j) == KeyWords::CELL_ROBOT && field->getRobot(i, j) != player) {
					unsigned char speed = field->getRobot(i, j)->getSpeed();
					Robot& robot = *field->getRobot(i, j);
					unsigned random_num = rand() % (KeyWords::DIRECTIONS_AMOUNT + robot.getAbilities().size());
					unsigned char x = rand() % field->getWidth(), y = rand() % field->getHeight();
					if (random_num < KeyWords::DIRECTIONS_AMOUNT) tryDoMove(robot, random_num);
					else upgradeAfterTryAbility(robot, random_num - KeyWords::DIRECTIONS_AMOUNT, x, y);
					skip_ij.push_back({ robot.posX(), robot.posY() });
				}
			}
		}
	}
	return;
}
void GameSession::executeStatuses() {
	for (unsigned i = 0; i < field->getHeight(); i++) {
		for (unsigned j = 0; j < field->getWidth(); j++) {
			if (field->getCellType(i, j) != KeyWords::CELL_ROBOT) continue;
			Robot& robot = *field->getRobot(i, j);

			for (int s = static_cast<int>(robot.getStatuses().size()) - 1; s >= 0; s--) {
				if (s >= static_cast<int>(robot.getStatuses().size())) {
					s = static_cast<int>(robot.getStatuses().size()) - 1;
					if (s < 0) break;
				}

				if (!robot.getStatuses()[s]->isTriggerOnTurn()) continue;

				if (robot.getStatuses()[s]->execute() == KeyWords::INTERACT_KILL) {
					handleRobotDeath(robot, i, j);
					break;
				}
			}
		}
	}
}

void GameSession::chargeBots() {
	for (unsigned i = 0; i < field->getHeight(); i++) {
		for (unsigned j = 0; j < field->getWidth(); j++) {
			if (field->getCellType(i, j) == KeyWords::CELL_ROBOT) {
				field->getRobot(i, j)->setEnergy(field->getRobot(i, j)->getEnergy() + step_charging >
					field->getRobot(i, j)->getMaxEnergy() ? field->getRobot(i, j)->getMaxEnergy() :
					field->getRobot(i, j)->getEnergy() + step_charging);
				field->getRobot(i, j)->setSpeed(default_speed);
			}
		}
	}
	ability_used_this_turn = false;
	if (difficulty.random_status_each_turn && game_code == KeyWords::DEFAULT) {
		StatusType st = static_cast<StatusType>(rand() % KeyWords::STATUSES_AMOUNT);
		player->applyStatus(StatusFactory::create(st, player));
	}
}
void GameSession::iterateFactories() {
	for (unsigned i = 0; i < field->getHeight() - 1; i++) {
		for (unsigned j = 0; j < field->getWidth() - 1; j++) {
			if (field->getCellType(i, j) == KeyWords::CELL_FACTORY_TL && field->getFactory(i, j)->nextIteration()) {
				//ITERATION
				if (field->getPassibility(i - 1, j) <= default_speed && field->getCellType(i - 1, j) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i - 1, j + 1) <= default_speed && field->getCellType(i - 1, j + 1) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i, j + 2) <= default_speed && field->getCellType(i, j + 2) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i + 1, j + 2) <= default_speed && field->getCellType(i + 1, j + 2) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i + 2, j + 1) <= default_speed && field->getCellType(i + 2, j + 1) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i + 2, j) <= default_speed && field->getCellType(i + 2, j) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i + 1, j - 1) <= default_speed && field->getCellType(i + 1, j - 1) == KeyWords::CELL_EMPTY
					|| field->getPassibility(i, j - 1) <= default_speed && field->getCellType(i, j - 1) == KeyWords::CELL_EMPTY) {

					unsigned spawn_i = i, spawn_j = j;

					while (field->getCellType(spawn_i, spawn_j) != KeyWords::CELL_EMPTY ||
						field->getPassibility(spawn_i, spawn_j) > default_speed ||
						spawn_i >= field->getHeight() || spawn_j >= field->getWidth()) {
						switch (rand() % 8) {
						case 0: spawn_i = i - 1; spawn_j = j;     break;
						case 1: spawn_i = i - 1; spawn_j = j + 1; break;
						case 2: spawn_i = i;     spawn_j = j + 2; break;
						case 3: spawn_i = i + 1; spawn_j = j + 2; break;
						case 4: spawn_i = i + 2; spawn_j = j + 1; break;
						case 5: spawn_i = i + 2; spawn_j = j;     break;
						case 6: spawn_i = i + 1; spawn_j = j - 1; break;
						case 7: spawn_i = i;     spawn_j = j - 1; break;
						}
					}

					Robot* spawned = new Robot(spawn_j, spawn_i, default_speed, false);
					for (unsigned r = 0; r < difficulty.enemy_rank_bonus; r++) {
						spawned->setExpPoints(spawned->getUpgradeExp());
					}
					field->setRobot(spawned, spawn_i, spawn_j);
					field->setCellType(KeyWords::CELL_ROBOT, spawn_i, spawn_j);
				}
			}
		}
	}
	return;
}

bool GameSession::upgradeAfterTryAbility(Robot& robot, size_t index, unsigned x, unsigned y) {
	if (&robot == player && difficulty.one_ability_per_turn && ability_used_this_turn) return false;

	const auto& ability = robot.getAbilities()[index];
	bool is_offensive = ability->getPower() > 0 && ability->getRadius() > 0;
	unsigned radius = ability->needsTarget() ? 0 : ability->getRadius();

	bool can_cast = (&robot == player) ? robot.canUseAbility(index, x, y) : false;
	bool result = robot.useAbility(index, x, y);
	if (can_cast) ability_used_this_turn = true;

	if (result == KeyWords::COMPLETED_MOVE && is_offensive) {
		return hasUpgradeAfterStrike(robot, x, y, radius);
	}
	return false;
}
bool GameSession::hasUpgradeAfterStrike(Robot& robot, unsigned x, unsigned y, unsigned radius) {
	bool upgrade_flag = false;
	if (!radius) {
		unsigned i = y, j = x;
		Robot* opponent = field->getRobot(i, j);
		if (!opponent) return false;
		if (!opponent->getHealthPoints()) {
			if (robot.setExpPoints(robot.getExpPoints() + getKillXP()) == KeyWords::MOVE_UPGRADE) upgrade_flag = true;
			handleRobotDeath(*opponent, i, j);
		}
		else if (robot.setExpPoints(robot.getExpPoints() + getInjureXP())) upgrade_flag = true;
	}
	else {
		for (unsigned i = 0; i < field->getHeight(); i++) {
			for (unsigned j = 0; j < field->getWidth(); j++) {
				if (field->getCellType(i, j) != KeyWords::CELL_ROBOT || field->getRobot(i, j)->isFriend() ||
					field->getDistance(robot.posX(), robot.posY(), j, i) > radius) continue;
				Robot* opponent = field->getRobot(i, j);
				if(!opponent->getHealthPoints()) {
					if (robot.setExpPoints(robot.getExpPoints() + getKillXP()) == KeyWords::MOVE_UPGRADE) upgrade_flag = true;
					handleRobotDeath(*opponent, i, j);
				}
				else if(robot.setExpPoints(robot.getExpPoints() + getInjureXP())) upgrade_flag = true;
			}
		}
	}
	return upgrade_flag;
}
vector<unique_ptr<Ability>> GameSession::getUniqueAbs() {
	vector<unique_ptr<Ability>> result;
	vector<unsigned char> abilities(KeyWords::ABILITIES_AMOUNT, 1);
	for (size_t i = 0; i < player->getAbilities().size(); i++) {
		abilities[static_cast<size_t>(player->getAbilities()[i]->getType())] = 0;
	}
	for (unsigned char i = 0; i < KeyWords::ABILITIES_AMOUNT; i++) {
		if (abilities[i]) {
			result.push_back(AbilityFactory::create(static_cast<AbilityType>(i), *player, field));
		}
	}
	return result;
}
void GameSession::generateStatuses() {
	unsigned possibility = 8;
	for (short i = 0; i < 2 * field->getHeight() * field->getWidth(); i++) {
		unsigned char cur_i = rand() % field->getHeight(), cur_j = rand() % field->getWidth();
		if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_EMPTY) {
			unsigned stat_amount = rand() % (possibility / 4);
			size_t statsSize = field->getCellStatuses(cur_i, cur_j).size();
			if (statsSize < 2 && stat_amount <= 2) {
				for (unsigned char j = 0; j < min(2 - field->getCellStatuses(cur_i, cur_j).size(), static_cast<size_t>(stat_amount)); j++) {
					StatusType type = static_cast<StatusType>(rand() % KeyWords::STATUSES_AMOUNT);
					field->setCellStatus(StatusFactory::create(type), cur_i, cur_j);
					possibility++;
				}
			}
		}
	}
}

void GameSession::prepareNextLevel() {
	player->setEnergy(0);
	if (!difficulty.keep_statuses_next_lvl) player->clearStatuses();
	player->setSpeed(default_speed);
	ability_used_this_turn = false;
	game_code = KeyWords::DEFAULT;
}

void GameSession::clearFieldForLevel() {
	field->setCellType(KeyWords::CELL_EMPTY, player->posY(), player->posX());
	delete field;
	player_spawn_x = player_spawn_x < field_width ? player_spawn_x : field_width - 1;
	player_spawn_y = player_spawn_y < field_height ? player_spawn_y : field_height - 1;
	player->setPosition(player_spawn_x, player_spawn_y);

	field = new Field(field_width, field_height);
	field->setRobot(player, player->posY(), player->posX());
	field->setCellType(KeyWords::CELL_ROBOT, player->posY(), player->posX());
}

void GameSession::spawnEnemy(unsigned x, unsigned y, unsigned rank) {
	if (field->getCellType(y, x) != KeyWords::CELL_EMPTY) return;
	rank += difficulty.enemy_rank_bonus;
	Robot* enemy = new Robot(x, y, default_speed, false, interact_heal, heal_energy, damage_energy);
	for (unsigned r = 1; r < rank; r++) enemy->setExpPoints(enemy->getUpgradeExp());
	AbilityType ab = static_cast<AbilityType>(rand() % KeyWords::ABILITIES_AMOUNT);
	enemy->addAbility(AbilityFactory::create(ab, *enemy, field));
	field->setRobot(enemy, y, x);
	field->setCellType(KeyWords::CELL_ROBOT, y, x);
}

void GameSession::generateRandomLevel(unsigned lvl) {
	clearFieldForLevel();
	for (unsigned k = 0; k < (field_width * field_height) / 10; k++) {
		unsigned i = rand() % field_height, j = rand() % field_width;
		if (field->getCellType(i, j) == KeyWords::CELL_EMPTY) field->setPassibility((rand() % 5) + 2, i, j);
	}
	for (unsigned e = 0; e < 1 + lvl; e++) {
		unsigned i = rand() % field_height, j = rand() % field_width;
		if (field->getCellType(i, j) == KeyWords::CELL_EMPTY && field->getPassibility(i, j) <= default_speed)
			spawnEnemy(j, i, lvl);
	}
	for (unsigned s = 0; s < lvl; s++) generateStatuses();
}

void GameSession::applyLoadedState(int _mode, unsigned short _level, unsigned char _w, unsigned char _h, Robot* _player, Field* _field) {
	field->setCellType(KeyWords::CELL_EMPTY, player->posY(), player->posX());
	delete player;
	delete field;
	mode_id = _mode;
	current_level = _level;
	field_width = _w;
	field_height = _h;
	player = _player;
	field = _field;
	game_code = KeyWords::DEFAULT;
}

void GameSession::setDifficulty(unsigned char diff_level) {
	difficulty = DifficultyConfig{};
	difficulty.level = diff_level;
	difficulty.enemy_rank_bonus = diff_level;

	bool mods[4] = { false, false, false, false };
	unsigned count = 0;
	while (count < diff_level && count < 4) {
		unsigned idx = rand() % 4;
		if (!mods[idx]) {
			mods[idx] = true;
			count++;
		}
	}
	difficulty.one_ability_per_turn = mods[0];
	difficulty.random_status_each_turn = mods[1];
	difficulty.keep_statuses_next_lvl = mods[2];
	difficulty.forbid_ability_upgrade = mods[3];
	ability_used_this_turn = false;
}


unsigned GameSession::getDistance(unsigned x_1, unsigned y_1, unsigned x_2, unsigned y_2) {
	unsigned x_dist = x_1 > x_2 ? x_1 - x_2 : x_2 - x_1;
	unsigned y_dist = y_1 > y_2 ? y_1 - y_2 : y_2 - y_1;
	return x_dist + y_dist;
}

void GameSession::setLevel(unsigned short _level) {
	if (_level == 65535) game_code = KeyWords::LIMIT_GAME_REACHED;
	else current_level = _level; return;
}
void GameSession::setFieldWidth(unsigned char _width) {
	if (_width >= 5 && _width <= 100) field_width = _width; return;
}
void GameSession::setFieldHeight(unsigned char _height) {
	if (_height >= 5 && _height <= 100) field_height = _height; return;
}
void GameSession::setPlayerSpawnX(unsigned char _x) {
	if (_x < field_width) player_spawn_x = _x; return;
}
void GameSession::setPlayerSpawnY(unsigned char _y) {
	if (_y < field_height) player_spawn_y = _y; return;
}
void GameSession::setInteractHeal(unsigned char _interact_heal) { interact_heal = _interact_heal; }
void GameSession::setStepCharging(unsigned char _step_charging) { step_charging = _step_charging; }
void GameSession::setHealEnergy(unsigned char _heal_energy) { heal_energy = _heal_energy; }
void GameSession::setDamageEnergy(unsigned char _damage_energy) { damage_energy = _damage_energy; }
void GameSession::setKillXP(unsigned char _xp) { kill_xp = _xp; }
void GameSession::setInjureXP(unsigned char _xp) { injure_xp = _xp; }
void GameSession::setDefaultSpeed(unsigned char _speed) { default_speed = _speed; }

GameSession::~GameSession() { 
	field->setCellType(KeyWords::CELL_EMPTY, player->posY(), player->posX());
	delete player;
	delete field; 
}