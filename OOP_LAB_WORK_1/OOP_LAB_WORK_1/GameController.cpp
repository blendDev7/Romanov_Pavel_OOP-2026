#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include <vector>

#include "GameController.h"
#include "Ability.h"
#include "AbilityFactory.h"
#include "Game.h"

using namespace std;

void GameController::input(const char* text, unsigned char& var, unsigned char _length, unsigned char min, unsigned char max) {
	unsigned result = 0;
	unsigned char length = _length > 3 ? 3 : _length;
	unsigned char cur_index = 0;

	while (true) {
		view.showText(text);
		if (cur_index) cout << result;

		wint_t key_code = input_sys.readRawKey();
		switch (key_code) {
		case KeyWords::KEY_ESC: view.clearScreen(); return;
		case KeyWords::KEY_BACKSPACE:
			if (cur_index) {
				result = result / 10;
				cur_index--;
			}
			break;
		case KeyWords::KEY_ENTER:
			if (!cur_index || min > result || result > max) break;
			var = result;
			view.clearScreen();
			return;
		default:
			if (cur_index < length && key_code >= KeyWords::KEY_0 && key_code <= KeyWords::KEY_9) {
				result = result * 10 + (key_code - KeyWords::KEY_0);
				cur_index++;
			}
			break;
		}
		view.clearScreen();
	}
}

char GameController::run() {
	unsigned char showFieldMode = 0;
	
	while (true) {
		view.showMenu(session);
		view.showChars(*session.getPlayer());
		view.showField(session, -1, -1, true, showFieldMode);
		view.showPlayersStatuses(session);
		view.showAbilities(session);
		view.showRobotsStatus(session);

		KeyHints hints{
			input_sys.getKeyLabel(GameCommand::UseAbility),
			input_sys.getKeyLabel(GameCommand::Restart),
			input_sys.getKeyLabel(GameCommand::ConfigureField),
			input_sys.getKeyLabel(GameCommand::OpenSettings),
			input_sys.getKeyLabel(GameCommand::ViewMode0),
			input_sys.getKeyLabel(GameCommand::ViewMode1),
			input_sys.getKeyLabel(GameCommand::ViewMode2),
			input_sys.getKeyLabel(GameCommand::ViewMode3),
			input_sys.getKeyLabel(GameCommand::SaveGame),
			input_sys.getKeyLabel(GameCommand::LoadGame)
		};
		view.showMainKeys(hints);

		Robot* player = session.getPlayer();
		switch (input_sys.readCommand()) {
		case GameCommand::BackOrExit: view.clearScreen(); return 0;
		case GameCommand::MoveUp:
			if (session.getGameCode() == KeyWords::DEFAULT && session.tryDoMove(*player, KeyWords::DIR_UP) == KeyWords::MOVE_UPGRADE)
				rankUpgrade();
			break;
		case GameCommand::MoveDown:
			if (session.getGameCode() == KeyWords::DEFAULT && session.tryDoMove(*player, KeyWords::DIR_DOWN) == KeyWords::MOVE_UPGRADE)
				rankUpgrade();
			break;
		case GameCommand::MoveLeft:
			if (session.getGameCode() == KeyWords::DEFAULT && session.tryDoMove(*player, KeyWords::DIR_LEFT) == KeyWords::MOVE_UPGRADE)
				rankUpgrade();
			break;
		case GameCommand::MoveRight:
			if (session.getGameCode() == KeyWords::DEFAULT && session.tryDoMove(*player, KeyWords::DIR_RIGHT) == KeyWords::MOVE_UPGRADE)
				rankUpgrade();
			break;
		case GameCommand::UseAbility:
			if (session.getGameCode() == KeyWords::DEFAULT) {
				view.clearScreen();
				if (selectAbilityMode() == KeyWords::MOVE_UPGRADE) rankUpgrade();
			}
			break;
		case GameCommand::ConfigureField:
			if (session.getGameCode() == KeyWords::DEFAULT) {
				view.clearScreen();
				session.restart();
				configuration_mode();
			}
			break;
		case GameCommand::Restart:
			view.clearScreen(); return 2;
		case GameCommand::OpenSettings:
			view.clearScreen();
			settings_mode();
			break;
		case GameCommand::ViewMode0: showFieldMode = 0; break;
		case GameCommand::ViewMode1: showFieldMode = 1; break;
		case GameCommand::ViewMode2: showFieldMode = 2; break;
		case GameCommand::ViewMode3: showFieldMode = 3; break;
		case GameCommand::SaveGame:
			if (session.getGameCode() == KeyWords::DEFAULT) save_sys.save(session);
			break;
		case GameCommand::LoadGame:
			if (session.getGameCode() == KeyWords::DEFAULT) {
				if (save_sys.peekMode() != 0 && save_sys.load(session, false)) {
					view.clearScreen();
					return KeyWords::GAME_LOAD;
				}
				view.showLoadError();
				input_sys.readRawKey();
			}
			break;
		case GameCommand::EndTurn:
			if (session.getGameCode() == KeyWords::DEFAULT) {
				session.moveBots();
				session.executeStatuses();
				session.chargeBots();
				session.iterateFactories();
			}
			break;
		default: break;
		}
		if (session.getGameCode() == KeyWords::LEVEL_WIN) {
			view.clearScreen();
			return 1;
		}
		view.clearScreen();
	}
}
void GameController::configuration_mode(){
	unsigned cur_i = 0, cur_j = 0;
	while (true) {
		view.showConfiguration(session, cur_i, cur_j);
		Field* field = session.getField();
		Robot* player = session.getPlayer();

		switch (wint_t key_code = input_sys.readRawKey()) {
		case KeyWords::KEY_ESC: session.setGameCode(KeyWords::DEFAULT); return;
		case KeyWords::KEY_UP: cur_i = cur_i > 0 ? cur_i - 1 : 0; break;
		case KeyWords::KEY_DOWN: cur_i = field->getHeight() > cur_i + 1 ? cur_i + 1 : cur_i; break;
		case KeyWords::KEY_LEFT: cur_j = cur_j > 0 ? cur_j - 1 : 0; break;
		case KeyWords::KEY_RIGHT: cur_j = field->getWidth() > cur_j + 1 ? cur_j + 1 : cur_j; break;

			//Wall
		case KeyWords::KEY_ENG_W: case KeyWords::KEY_ENG_LITTLE_W: case KeyWords::KEY_RUS_W: case KeyWords::KEY_RUS_LITTLE_W:
			if (field->getRobot(cur_i, cur_j) == player) session.setGameCode(KeyWords::PLACEMENT_ERROR);
			else {
				if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) delete (field->getRobot(cur_i, cur_j));
				field->setCellType(KeyWords::CELL_EMPTY, cur_i, cur_j);
				field->setRobot(nullptr, cur_i, cur_j);
				field->setPassibility(6, cur_i, cur_j);
				field->setConstVisibility(false, cur_i, cur_j);
			}
			break;

			//Cell Passibilities
		case KeyWords::KEY_2: case KeyWords::KEY_3: case KeyWords::KEY_4: case KeyWords::KEY_5:
			if (field->getRobot(cur_i, cur_j) == player) session.setGameCode(KeyWords::PLACEMENT_ERROR);
			else {
				if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) delete (field->getRobot(cur_i, cur_j));
				field->setCellType(KeyWords::CELL_EMPTY, cur_i, cur_j);
				field->setRobot(nullptr, cur_i, cur_j);
				field->setPassibility(key_code - KeyWords::KEY_0, cur_i, cur_j);
				field->setConstVisibility(false, cur_i, cur_j);
			}
			break;

			//Friend
		case KeyWords::KEY_ENG_F: case KeyWords::KEY_ENG_LITTLE_F: case KeyWords::KEY_RUS_F: case KeyWords::KEY_RUS_LITTLE_F:
			if (field->getRobot(cur_i, cur_j) == player) session.setGameCode(KeyWords::PLACEMENT_ERROR);
			else if (field->getPassibility(cur_i, cur_j) <= session.getDefaultSpeed()) {
				if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) delete (field->getRobot(cur_i, cur_j));
				field->setCellType(KeyWords::CELL_ROBOT, cur_i, cur_j);
				field->setRobot(new Robot(cur_j, cur_i, session.getDefaultSpeed(), true, session.getInteractHeal(), 
					session.getHealEnergy(), session.getDamageEnergy()), cur_i, cur_j);
				field->setConstVisibility(false, cur_i, cur_j);

				Robot* spawned = field->getRobot(cur_i, cur_j);
				AbilityType ability = (rand() % 2) ? AbilityType::Healing : AbilityType::Teleportation;
				spawned->addAbility(AbilityFactory::create(ability, *spawned, session.getFieldRef()));
			}
			break;

			//Enemy
		case KeyWords::KEY_ENG_E: case KeyWords::KEY_ENG_LITTLE_E: case KeyWords::KEY_RUS_E: case KeyWords::KEY_RUS_LITTLE_E:
			if (field->getRobot(cur_i, cur_j) == player) session.setGameCode(KeyWords::PLACEMENT_ERROR);
			else if (field->getPassibility(cur_i, cur_j) <= session.getDefaultSpeed()) {
				if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) delete (field->getRobot(cur_i, cur_j));
				field->setCellType(KeyWords::CELL_ROBOT, cur_i, cur_j);
				field->setRobot(new Robot(cur_j, cur_i, session.getDefaultSpeed(), false, session.getInteractHeal(),
					session.getHealEnergy(), session.getDamageEnergy()), cur_i, cur_j);
				field->setConstVisibility(false, cur_i, cur_j);
				
				Robot* spawned = field->getRobot(cur_i, cur_j);
				AbilityType ability = (rand() % 2) ? AbilityType::Healing : AbilityType::Teleportation;
				spawned->addAbility(AbilityFactory::create(ability, *spawned, session.getFieldRef()));
			}
			break;

			//Factory (Generator)
		case KeyWords::KEY_ENG_G: case KeyWords::KEY_ENG_LITTLE_G: case KeyWords::KEY_RUS_G: case KeyWords::KEY_RUS_LITTLE_G:
			if (cur_i + 1 >= field->getHeight() || cur_j + 1 >= field->getWidth()) break;
			if (field->getRobot(cur_i, cur_j) == player || field->getRobot(cur_i, cur_j + 1) == player ||
				field->getRobot(cur_i + 1, cur_j) == player || field->getRobot(cur_i + 1, cur_j + 1) == player) session.setGameCode(KeyWords::PLACEMENT_ERROR);
			else {
				if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i, cur_j + 1) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j + 1) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i + 1, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i + 1, cur_j) <= KeyWords::CELL_FACTORY_BR) break;
				if (field->getCellType(cur_i + 1, cur_j + 1) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i + 1, cur_j + 1) <= KeyWords::CELL_FACTORY_BR) break;

				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) { delete (field->getRobot(cur_i, cur_j)); field->setRobot(nullptr, cur_i, cur_j); }
				if (field->getCellType(cur_i, cur_j + 1) == KeyWords::CELL_ROBOT) { delete (field->getRobot(cur_i, cur_j + 1)); field->setRobot(nullptr, cur_i, cur_j + 1); }
				if (field->getCellType(cur_i + 1, cur_j) == KeyWords::CELL_ROBOT) { delete (field->getRobot(cur_i + 1, cur_j)); field->setRobot(nullptr, cur_i + 1, cur_j); }
				if (field->getCellType(cur_i + 1, cur_j + 1) == KeyWords::CELL_ROBOT) { delete (field->getRobot(cur_i + 1, cur_j + 1)); field->setRobot(nullptr, cur_i + 1, cur_j + 1); }

				field->setCellType(KeyWords::CELL_FACTORY_TL, cur_i, cur_j); field->setPassibility(6, cur_i, cur_j);
				field->setCellType(KeyWords::CELL_FACTORY_TR, cur_i, cur_j + 1); field->setPassibility(6, cur_i, cur_j + 1);
				field->setCellType(KeyWords::CELL_FACTORY_BL, cur_i + 1, cur_j); field->setPassibility(6, cur_i + 1, cur_j);
				field->setCellType(KeyWords::CELL_FACTORY_BR, cur_i + 1, cur_j + 1); field->setPassibility(6, cur_i + 1, cur_j + 1);
				field->setFactory(new Factory(cur_j, cur_i), cur_i, cur_j);
				field->setConstVisibility(false, cur_i, cur_j);
			}
			break;

			//Delete
		case KeyWords::KEY_ENG_D: case KeyWords::KEY_ENG_LITTLE_D: case KeyWords::KEY_RUS_D: case KeyWords::KEY_RUS_LITTLE_D:
			if (field->getRobot(cur_i, cur_j) == player) session.setGameCode(KeyWords::PLACEMENT_ERROR);
			else if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) {
				unsigned fctr_i, fctr_j;
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_FACTORY_TL) { fctr_i = cur_i;	  fctr_j = cur_j; }
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_FACTORY_TR) { fctr_i = cur_i;	  fctr_j = cur_j - 1; }
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_FACTORY_BL) { fctr_i = cur_i - 1;  fctr_j = cur_j; }
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_FACTORY_BR) { fctr_i = cur_i - 1;  fctr_j = cur_j - 1; }

				delete field->getFactory(fctr_i, fctr_j);
				field->setFactory(nullptr, fctr_i, fctr_j);
				field->setCellType(KeyWords::CELL_EMPTY, fctr_i, fctr_j); field->setPassibility(1, fctr_i, fctr_j);
				field->setCellType(KeyWords::CELL_EMPTY, fctr_i, fctr_j + 1); field->setPassibility(1, fctr_i, fctr_j + 1);
				field->setCellType(KeyWords::CELL_EMPTY, fctr_i + 1, fctr_j); field->setPassibility(1, fctr_i + 1, fctr_j);
				field->setCellType(KeyWords::CELL_EMPTY, fctr_i + 1, fctr_j + 1); field->setPassibility(1, fctr_i + 1, fctr_j + 1);
			}
			else {
				if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) delete (field->getRobot(cur_i, cur_j));
				field->setCellType(KeyWords::CELL_EMPTY, cur_i, cur_j);
				field->setPassibility(1, cur_i, cur_j);
				field->setRobot(nullptr, cur_i, cur_j);
			}
			break;
		}
		view.clearScreen();
	}
}

void GameController::settings_mode() {
	unsigned char cur_index = 0;
	while (true) {
		view.showSettings(session, cur_index);

		switch (input_sys.readRawKey()) {
		case KeyWords::KEY_UP:	 cur_index = cur_index != 0 ? cur_index - 1 : 10; break;
		case KeyWords::KEY_DOWN: cur_index = cur_index < 10 ? cur_index + 1 : 0;  break;
		case KeyWords::KEY_ENTER:
			view.clearScreen();
			unsigned char temp;
			switch (cur_index) {
			case 0:  input("Введите ширину поля (5-100): ", temp, 3, 5, 100); 
				session.setFieldWidth(temp); break;
			case 1:  input("Введите высоту поля (5-100): ", temp, 3, 5, 100); 
				session.setFieldHeight(temp); break;
			case 2:  input("Введите координату X спавна (меньше ширины поля): ", temp, 3, 0, session.getFieldWidth() - 1); 
				session.setPlayerSpawnX(temp); break;
			case 3:  input("Введите координату Y спавна (меньше высоты поля): ", temp, 3, 0, session.getFieldHeight() - 1); 
				session.setPlayerSpawnY(temp); break;
			case 4:  input("Введите количество очков лечения (0-10): ", temp, 2, 0, 10); 
				session.setInteractHeal(temp); break;
			case 5:  input("Введите прибавку энергии после хода (0-5): ", temp, 1, 0, 5); 
				session.setStepCharging(temp); break;
			case 6:  input("Введите затрату энергии на лечение (0-5): ", temp, 1, 0, 5); 
				session.setHealEnergy(temp); break;
			case 7:  input("Введите затрату энергии на атаку (0-5): ", temp, 1, 0, 5); 
				session.setDamageEnergy(temp); break;
			case 8:  input("Введите прибавку очков опыта при убийстве (5-50): ", temp, 2, 5, 50); 
				session.setKillXP(temp); break;
			case 9:	 input("Введите прибавку очков опыта при ранении (5-50): ", temp, 2, 5, 50); 
				session.setInjureXP(temp); break;
			case 10: input("Введите скорость роботов (1-5): ", temp, 1, 1, 5); 
				session.setDefaultSpeed(temp); break;
			}
			break;
		case KeyWords::KEY_ESC: return;
		}
		view.clearScreen();
	}
}

void GameController::chooseFirstAbility() {
	unsigned char chosed_index = 0;
	while (true) {
		view.showAbilityChose(session, chosed_index);
		switch (input_sys.readRawKey()) {
		case KeyWords::KEY_ESC: exit(0);
		case KeyWords::KEY_UP:
			chosed_index = chosed_index == 0 ? 3 : chosed_index - 1; break;
		case KeyWords::KEY_DOWN:
			chosed_index = chosed_index == 3 ? 0 : chosed_index + 1; break;
		case KeyWords::KEY_ENTER:
			session.getPlayer()->addAbility(AbilityFactory::create(static_cast<AbilityType>(chosed_index), *session.getPlayer(), session.getFieldRef()));
			view.clearScreen();
			return;
		}
		view.clearScreen();
	}
}
bool GameController::selectAbilityMode() {
	if (session.getDifficulty().one_ability_per_turn && session.isAbilityUsedThisTurn()) return false;

	unsigned char chosed_index = 0;
	while (true) {
		view.showPlayersAbilities(session, chosed_index);

		switch (input_sys.readRawKey()) {
		case KeyWords::KEY_ESC: return 0;
		case KeyWords::KEY_UP:
			chosed_index = chosed_index == 0 ? session.getPlayer()->getAbilities().size() - 1 : chosed_index - 1; break;
		case KeyWords::KEY_DOWN:
			chosed_index = chosed_index == session.getPlayer()->getAbilities().size() - 1 ? 0 : chosed_index + 1; break;
		case KeyWords::KEY_ENTER:
			if (session.getPlayer()->getAbilities()[chosed_index]->needsTarget()) {
				view.clearScreen();
				pair<char, char> cell = selectFieldCell(chosed_index);
				if (cell.first >= 0 && cell.second >= 0) {
					return session.upgradeAfterTryAbility(*session.getPlayer(), chosed_index, cell.second, cell.first);
				}
			}
			else {
				return session.upgradeAfterTryAbility(*session.getPlayer(), chosed_index, 0, 0);
			}
			break;
		}
		view.clearScreen();
	}
}
pair<char, char> GameController::selectFieldCell(unsigned char chosed_index) {
	char cur_i = 0, cur_j = 0;
	while (true) {
		view.showFieldCells(session, cur_i, cur_j);
		Field* field = session.getField();
		Robot* player = session.getPlayer();

		switch (input_sys.readRawKey()) {
		case KeyWords::KEY_ESC: return {-1, -1};
		case KeyWords::KEY_UP: cur_i = cur_i > 0 ? cur_i - 1 : 0; break;
		case KeyWords::KEY_DOWN: cur_i = field->getHeight() > cur_i + 1 ? cur_i + 1 : cur_i; break;
		case KeyWords::KEY_LEFT: cur_j = cur_j > 0 ? cur_j - 1 : 0; break;
		case KeyWords::KEY_RIGHT: cur_j = field->getWidth() > cur_j + 1 ? cur_j + 1 : cur_j; break;
		case KeyWords::KEY_ENTER:
			if (session.getPlayer()->canUseAbility(chosed_index, cur_j, cur_i)) return { cur_i, cur_j };
			break;
		}
		view.clearScreen();
	}
}
void GameController::rankUpgrade() {
	view.clearScreen();
	unsigned char chosed_index = 0;
	while (true) {
		view.upgradeMenu(session, chosed_index);
		switch (input_sys.readRawKey()) {
		case KeyWords::KEY_UP: chosed_index = chosed_index == 0 ? 1 : 0; break;
		case KeyWords::KEY_DOWN: chosed_index = chosed_index == 1 ? 0 : 1; break;
		case KeyWords::KEY_ENTER:
			if (!chosed_index && !session.getUniqueAbs().empty()) {
				vector<unique_ptr<Ability>> abilities = session.getUniqueAbs();
				bool back = false;
				while (!back) {
					view.clearScreen();
					view.showUniqueAbs(session, chosed_index);
					switch (input_sys.readRawKey()) {
					case KeyWords::KEY_ESC: back = true; break;
					case KeyWords::KEY_UP: chosed_index = chosed_index == 0 ? abilities.size() - 1 : chosed_index - 1; break;
					case KeyWords::KEY_DOWN: chosed_index = chosed_index == abilities.size() - 1 ? 0 : chosed_index + 1; break;
					case KeyWords::KEY_ENTER:
						session.getPlayer()->addAbility(move(abilities[chosed_index]));
						return;
					}
				}
				chosed_index = 0;
			}
			else if(chosed_index && !session.getDifficulty().forbid_ability_upgrade) {
				chosed_index = 0;
				bool back = false;
				while (!back) {
					view.clearScreen();
					view.showPlayersAbilities(session, chosed_index);
					switch (input_sys.readRawKey()) {
					case KeyWords::KEY_ESC: back = true; break;
					case KeyWords::KEY_UP: chosed_index = chosed_index == 0 ? session.getPlayer()->getAbilities().size() - 1 : chosed_index - 1; break;
					case KeyWords::KEY_DOWN: chosed_index = chosed_index == session.getPlayer()->getAbilities().size() - 1 ? 0 : chosed_index + 1; break;
					case KeyWords::KEY_ENTER:
						session.getPlayer()->getAbilities()[chosed_index]->upgrade();
						return;
					}
				}
				chosed_index = 0;
			}
			else if (session.getUniqueAbs().empty() && session.getDifficulty().forbid_ability_upgrade) return;
		}
		view.clearScreen();
	}
}
