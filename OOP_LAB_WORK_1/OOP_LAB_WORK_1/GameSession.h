#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include <vector>
#include <memory>
#include "Field.h"
#include "Robot.h"
#include "Factory.h"
#include "Cell.h"
#include "KeyWords.h"

class Ability;

using namespace std;

class GameSession {
	unsigned char field_width = 20;
	unsigned char field_height = 10;
	unsigned char player_spawn_x = 10;
	unsigned char player_spawn_y = 5;

	Robot* player = nullptr;
	Field* field = nullptr;

	int mode_id = 0;
	char game_code = 0;
	unsigned short current_level = 1;

	unsigned char interact_heal = 3;
	unsigned char step_charging = 1;
	unsigned char heal_energy = 1;
	unsigned char damage_energy = 3;
	unsigned char kill_xp = 10;
	unsigned char injure_xp = 3;
	unsigned char default_speed = 1;

	DifficultyConfig difficulty;
	bool ability_used_this_turn = false;

	void handleRobotDeath(Robot& robot, unsigned i, unsigned j);

public:
	GameSession();

	unsigned getDistance(unsigned x_1, unsigned y_1, unsigned x_2, unsigned y_2);

	void restart();
	void moveBots();
	void executeStatuses();
	void chargeBots();
	void iterateFactories();
	void generateStatuses();

	bool upgradeAfterTryAbility(Robot& robot, size_t index, unsigned x = 0, unsigned y = 0);
	vector<unique_ptr<Ability>> getUniqueAbs();

	Field* getField() { return field; }
	Field* const& getFieldRef() const { return field; }
	Robot* getPlayer() { return player; }

	bool tryDoMove(Robot& robot, char dir);
	bool hasUpgradeAfterStrike(Robot& robot, unsigned x, unsigned y, unsigned radius = 0);

	char getGameCode()              const { return game_code; }
	unsigned short getLevel()       const { return current_level; }
	unsigned char getFieldWidth()   const { return field_width; }
	unsigned char getFieldHeight()  const { return field_height; }
	unsigned char getPlayerSpawnX() const { return player_spawn_x; }
	unsigned char getPlayerSpawnY() const { return player_spawn_y; }
	unsigned char getInteractHeal() const { return interact_heal; }
	unsigned char getStepCharging() const { return step_charging; }
	unsigned char getHealEnergy()   const { return heal_energy; }
	unsigned char getDamageEnergy() const { return damage_energy; }
	unsigned char getKillXP()       const { return kill_xp; }
	unsigned char getInjureXP()     const { return injure_xp; }
	unsigned char getDefaultSpeed() const { return default_speed; }

	void setGameCode(char code) { game_code = code; }
	void setLevel(unsigned short _level);
	void setFieldWidth(unsigned char _width);
	void setFieldHeight(unsigned char _height);
	void setPlayerSpawnX(unsigned char _x);
	void setPlayerSpawnY(unsigned char _y);
	void setInteractHeal(unsigned char _interact_heal);
	void setStepCharging(unsigned char _step_charging);
	void setHealEnergy(unsigned char _heal_energy);
	void setDamageEnergy(unsigned char _damage_energy);
	void setKillXP(unsigned char _xp);
	void setInjureXP(unsigned char _xp);
	void setDefaultSpeed(unsigned char _speed);

	int getModeId() const { return mode_id; }
	void setModeId(int id) { mode_id = id; }
	void setAbilityUsedThisTurn(bool used) { ability_used_this_turn = used; }

	void prepareNextLevel();
	void clearFieldForLevel();
	void spawnEnemy(unsigned x, unsigned y, unsigned rank = 1);
	void generateRandomLevel(unsigned lvl);

	void applyLoadedState(int _mode, unsigned short _level, unsigned char _w, unsigned char _h, Robot* _player, Field* _field);

	void setDifficulty(unsigned char diff_level);
	const DifficultyConfig& getDifficulty() const { return difficulty; }
	void setDifficultyConfig(const DifficultyConfig& cfg) { difficulty = cfg; }
	bool isAbilityUsedThisTurn() const { return ability_used_this_turn; }
	
	~GameSession();
};

#endif
