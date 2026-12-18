#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include <vector>

#include "ConsoleView.h"
#include "Ability.h"

using namespace std;

void ConsoleView::showText(const char* text) { cout << text; return; }
void ConsoleView::clearScreen() { system("cls"); return; }
void ConsoleView::showMainKeys(const KeyHints& keys) const {
	cout << endl << endl << "[" << keys.ability <<  "] - Применить способность";
	cout << endl << endl << "[" << keys.restart <<  "] - Рестарт";
	cout << endl <<         "[" << keys.config <<	"] - Конфигуратор | [" << keys.settings << "] - Настройки";
	cout << endl << endl << "[" << keys.mode0 <<	"][" << keys.mode1 << "][" << keys.mode2 << "][" << keys.mode3 << "] - Смена режимов отображения" << endl;
	cout << endl <<         "[" << keys.save <<		"] - Сохранить игру | [" << keys.load << "] - Загрузить игру";
	cout << endl <<         "[ESC] - Выход";
}
void ConsoleView::showField(GameSession& session, int cursor_i, int cursor_j, bool vision_flag, unsigned char mode) const {
	Field* field = session.getField();
	Robot* player = session.getPlayer();

	unsigned field_width = field->getWidth();
	unsigned field_height = field->getHeight();

	cout << "╔"; for (unsigned i = 0; i < field_width; i++) { cout << "═"; } cout << "╗" << endl;
	for (unsigned i = 0; i < field_height; i++) {
		cout << "║";
		for (unsigned j = 0; j < field_width; j++) {
			if (i == cursor_i && j == cursor_j) cout << "X";
			else if (vision_flag && !field->isConstVisible(i, j) &&
				session.getDistance(player->posX(), player->posY(), j, i) > player->getVisionRadius()) {
				cout << "░";
			}
			else {
				if (field->getCellType(i, j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(i, j) <= KeyWords::CELL_FACTORY_BR) {
					switch (field->getCellType(i, j)) {
					case KeyWords::CELL_FACTORY_TL: cout << "┌"; break;
					case KeyWords::CELL_FACTORY_TR: cout << "┐"; break;
					case KeyWords::CELL_FACTORY_BL: cout << "└"; break;
					case KeyWords::CELL_FACTORY_BR: cout << "┘"; break;
					}
				}
				else if (field->getCellType(i, j) == KeyWords::CELL_ROBOT) {
					if (field->getCellType(i, j) == KeyWords::CELL_ROBOT && field->getRobot(i, j) == player) cout << "\033[34m▲\033[0m";
					else if (field->getRobot(i, j)->isFriend()) cout << "\033[32m◊\033[0m";
					else {
						if (mode == 1) cout << "\033[37;41m◊\033[0m";
						else cout << "\033[31m◊\033[0m";
					}
				}
				else if (field->getPassibility(i, j) > 5) {
					if (mode == 2 && player->getSpeed() < field->getPassibility(i, j)) cout << "\033[31m█\033[0m";
					else if (mode == 3 && field->getCellStatuses(i, j).size()) cout << "\033[35m█\033[0m";
					else cout << "█";
					if (vision_flag) field->setConstVisibility(true, i, j);
				}
				else if (field->getPassibility(i, j) == 5) { 
					if (mode == 2 && player->getSpeed() < field->getPassibility(i, j)) cout << "\033[37;41m■\033[0m";
					else if (mode == 3 && field->getCellStatuses(i, j).size()) cout << "\033[37;45m■\033[0m";
					else cout << "■"; 
				}
				else if (field->getPassibility(i, j) == 4) {
					if (mode == 2 && player->getSpeed() < field->getPassibility(i, j)) cout << "\033[37;41m□\033[0m";
					else if (mode == 3 && field->getCellStatuses(i, j).size()) cout << "\033[37;45m□\033[0m";
					else cout << "□";
				}
				else if (field->getPassibility(i, j) == 3) {
					if (mode == 2 && player->getSpeed() < field->getPassibility(i, j)) cout << "\033[37;41m▪\033[0m";
					else if (mode == 3 && field->getCellStatuses(i, j).size()) cout << "\033[37;45m▪\033[0m";
					else cout << "▪";
				}
				else if (field->getPassibility(i, j) == 2) {
					if (mode == 2 && player->getSpeed() < field->getPassibility(i, j)) cout << "\033[37;41m▫\033[0m";
					else if (mode == 3 && field->getCellStatuses(i, j).size()) cout << "\033[37;45m▫\033[0m";
					else cout << "▫";
				}
				else { 
					if (mode == 3 && field->getCellStatuses(i, j).size()) cout << "\033[37;45m \033[0m";
					else cout << " "; 
				}
			}
		}
		cout << "║" << endl;
	}
	cout << "╚"; for (unsigned i = 0; i < field_width; i++) { cout << "═"; } cout << "╝";
	return;
}

void ConsoleView::showChars(Robot& robot) const {
	cout << endl << "=======[ХАРАКТЕРИСТИКИ]=======" << endl;
	cout << "Ранг: [" << robot.getRank() << "]" << endl;
	cout << "XP: " << robot.getExpPoints() << "/" << robot.getUpgradeExp() << "" << endl;
	cout << "HP: " << robot.getHealthPoints() << "/" << robot.getMaxHealth() << " ♥" << endl;
	cout << "Очки атаки: " << robot.getAttackPoints() << endl;
	cout << "Энергия: " << robot.getEnergy() << " / " << robot.getMaxEnergy() << endl << endl;
	return;
}
void ConsoleView::showAbilities(GameSession& session) const {
	Robot* player = session.getPlayer();
	cout << endl << "========[СПОСОБНОСТИ]=========" << endl;
	for (size_t i = 0; i < player->getAbilities().size(); i++) {
		AbilityType type = player->getAbilities()[i]->getType();
		switch (type) {
		case AbilityType::FarHit: cout << "Дальний удар"; break;
		case AbilityType::Healing: cout << "Лечение"; break;
		case AbilityType::HitAround: cout << "Удар вокруг"; break;
		case AbilityType::Teleportation: cout << "Телепортация"; break;
		}
		cout << " [Энрг " << player->getAbilities()[i]->getCost() << "]";
		if (type != AbilityType::Healing) cout << " [Рад " << player->getAbilities()[i]->getRadius() << "]";
		if (type != AbilityType::Teleportation && type != AbilityType::Healing) 
			cout << " [Урон " << (int)player->getAbilities()[i]->getPower() << "]";
		else if (type != AbilityType::Teleportation) cout << " [♥ " << (int)player->getAbilities()[i]->getPower() << "]";
		cout << endl;
	}
	return;
}
void ConsoleView::showAbilityChose(GameSession& session, unsigned char chosed_index) const {
	cout << "===[Выберите первую способность]===" << endl;
	cout << "  [Удар вокруг]";	 if (chosed_index == 0) { cout << " <<";	  } cout << endl;
	cout << "  [Дальний удар]"; if (chosed_index == 1) { cout << " <<";	  } cout << endl;
	cout << "  [Лечение]";		 if (chosed_index == 2) { cout << " <<"; } cout << endl;
	cout << "  [Телепортация]"; if (chosed_index == 3) { cout << " <<";	  } cout << endl;
	return;
}
void ConsoleView::showPlayersAbilities(GameSession& session, unsigned char chosed_index) const {
	cout << "===[Выберите способность]===" << endl;
	for (size_t i = 0; i < session.getPlayer()->getAbilities().size(); i++) {
		string name;
		switch (session.getPlayer()->getAbilities()[i]->getType()) {
		case AbilityType::FarHit: name = "Дальний удар"; break;
		case AbilityType::Healing: name = "Лечение"; break;
		case AbilityType::HitAround: name = "Удар вокруг"; break;
		case AbilityType::Teleportation: name = "Телепортация"; break;
		}
		cout << "[" << name << "]"; 
		if (chosed_index == i) cout << " <<";
		cout << endl;
	}
}
void ConsoleView::showPlayersStatuses(GameSession& session) const {
	cout << endl << "==========[ЭФФЕКТЫ]===========" << endl;
	for (const auto& status : session.getPlayer()->getStatuses()) {
		StatusType type = status->getType();
		switch (type) {
		case StatusType::Shield:	 cout << "Щит";		  break;
		case StatusType::SlowMotion: cout << "Замедление"; break;
		case StatusType::OverLoad:	 cout << "Перегрузка"; break;
		case StatusType::Burning:	 cout << "Горение";	  break;
		}
		if (type == StatusType::SlowMotion) cout << " [Ходы " << status->getValue() << "]";
		if (type == StatusType::Burning) cout << " [Ходы " << status->getValue() << "]";
		if (type == StatusType::Shield) cout << " [♥ " << status->getValue() << "]";
		cout << endl;
	}
	return;
}
void ConsoleView::showRobotsStatus(GameSession& session) const {
	Field* field = session.getField();
	Robot* player = session.getPlayer();

	cout << endl << "=====[СОСТОЯНИЕ СОСЕДЕЙ]======" << endl;
	Robot* top_robot;
	Robot* right_robot;
	Robot* bottom_robot;
	Robot* left_robot;
	if (player->posY() != 0)					  top_robot = field->getRobot(player->posY() - 1, player->posX());	  else top_robot = nullptr;
	if (player->posX() != field->getWidth() - 1)  right_robot = field->getRobot(player->posY(), player->posX() + 1);  else right_robot = nullptr;
	if (player->posY() != field->getHeight() - 1) bottom_robot = field->getRobot(player->posY() + 1, player->posX()); else bottom_robot = nullptr;
	if (player->posX() != 0)					  left_robot = field->getRobot(player->posY(), player->posX() - 1);	  else left_robot = nullptr;

	if (top_robot != nullptr)
		cout << "[TOP]: " << top_robot->getHealthPoints() << "HP | " <<
		top_robot->getEnergy() << " ENERGY | Rank [" <<
		top_robot->getRank() << "] | " <<
		top_robot->getExpPoints() << "XP" << endl;
	if (right_robot != nullptr)
		cout << "[RIGHT]: " << right_robot->getHealthPoints() << "HP | " <<
		right_robot->getEnergy() << " ENERGY | Rank [" <<
		right_robot->getRank() << "] | " <<
		right_robot->getExpPoints() << "XP" << endl;
	if (bottom_robot != nullptr)
		cout << "[BOTTOM]: " << bottom_robot->getHealthPoints() << "HP | " <<
		bottom_robot->getEnergy() << " ENERGY | Rank [" <<
		bottom_robot->getRank() << "] | " <<
		bottom_robot->getExpPoints() << "XP" << endl;
	if (left_robot != nullptr)
		cout << "[LEFT]: " << left_robot->getHealthPoints() << "HP | " <<
		left_robot->getEnergy() << " ENERGY | Rank [" <<
		left_robot->getRank() << "] | " <<
		left_robot->getExpPoints() << "XP" << endl;

	cout << endl;
	return;
}
void ConsoleView::showMenu(GameSession& session) const {
	if (session.getGameCode() == KeyWords::LIMIT_GAME_REACHED)
		cout << endl << "\033[32mПоздравляем! Вы достигли максимально возможного уровня! " << endl <<
		"Нажмите [R], чтобы начать заново. Уровень будет сброшен до 1го!\033[0m" << endl << endl;
	if (session.getGameCode() == KeyWords::LEVEL_LOSE) cout << endl << "\033[31mВы проиграли! Нажмите [R], чтобы начать заново\033[0m" << endl << endl;
	if (session.getGameCode() == KeyWords::LEVEL_WIN) cout << endl << "\033[32mВы победили! Нажмите [R], чтобы начать заново\033[0m" << endl << endl;

	cout << "================[MAIN WINDOW]================" << endl << endl;
	cout << "LEVEL >> " << session.getLevel() << endl;

	const auto& diff = session.getDifficulty();
	//const char* diff_names[] = { "Лёгкая", "Средняя", "Сложная" };
	//cout << "Сложность: " << diff_names[diff.level % 3] << endl;
	if (diff.one_ability_per_turn)    cout << "  Модификатор: 1 способность за ход" << endl;
	if (diff.random_status_each_turn) cout << "  Модификатор: случайный статус каждый ход" << endl;
	if (diff.keep_statuses_next_lvl)  cout << "  Модификатор: статусы сохраняются между уровнями" << endl;
	if (diff.forbid_ability_upgrade)  cout << "  Модификатор: улучшение способностей запрещено" << endl;

	return;
}
void ConsoleView::showSettings(GameSession& session, unsigned char cur_index) const {
	cout << "=================[SETTINGS]==================" << endl << endl;

	cout << "Ширина поля: " << (int)session.getFieldWidth();					if (cur_index == 0)	cout << " <<"; cout << endl;
	cout << "Высота поля: " << (int)session.getFieldHeight();					if (cur_index == 1)	cout << " <<"; cout << endl;
	cout << "Ширина и высота изменятся только после перехода" << endl; 
	cout << "на следующий уровень(режимы Случайный и Бесконечный)" << endl;
	cout << "Координата X спавна: " << (int)session.getPlayerSpawnX();			if (cur_index == 2)	cout << " <<"; cout << endl;
	cout << "Координата Y спавна: " << (int)session.getPlayerSpawnY();			if (cur_index == 3)	cout << " <<"; cout << endl;
	cout << endl;
	cout << "Количество очков лечения: " << (int)session.getInteractHeal();		if (cur_index == 4)	cout << " <<"; cout << endl;
	cout << "Прибавка энергии после хода: " << (int)session.getStepCharging();	if (cur_index == 5)	cout << " <<"; cout << endl;
	cout << "Затрата энергии на лечение: " << (int)session.getHealEnergy();		if (cur_index == 6)	cout << " <<"; cout << endl;
	cout << "Затрата энергии на атаку: " << (int)session.getDamageEnergy();		if (cur_index == 7)	cout << " <<"; cout << endl;
	cout << "Прибавка очков опыта при убийстве: " << (int)session.getKillXP();	if (cur_index == 8)	cout << " <<"; cout << endl;
	cout << "Прибавка очков опыта при ранении: " << (int)session.getInjureXP();	if (cur_index == 9)	cout << " <<"; cout << endl;
	cout << "Скорость роботов: " << (int)session.getDefaultSpeed();				if (cur_index == 10) cout << " <<"; cout << endl;
	return;
}
void ConsoleView::showConfiguration(GameSession& session, unsigned cur_i, unsigned cur_j) const {
	Field* field = session.getField();
	cout << "============[FIELD CONFIGURATION]============" << endl << endl;

	if (session.getGameCode() == KeyWords::PLACEMENT_ERROR) cout << "\033[31mНельзя заменить клетку, занятую игроком!\033[0m" << endl << endl;

	cout << "Статус клетки: ";

	if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) {
		switch (field->getCellType(cur_i, cur_j)) {
		case 30: cout << "<┌>" << endl << endl; break;
		case 31: cout << "<┐>" << endl << endl; break;
		case 32: cout << "<└>" << endl << endl; break;
		case 33: cout << "<┘>" << endl << endl; break;
		}
	}
	else if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) { //Robot
		if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT && field->getRobot(cur_i, cur_j) == session.getPlayer()) cout << "<\033[34m▲\033[0m>" << endl << endl;
		else if (field->getRobot(cur_i, cur_j)->isFriend()) cout << "<\033[32m◊\033[0m>" << endl << endl;
		else cout << "<\033[31m◊\033[0m>" << endl << endl;
	}
	else if (field->getPassibility(cur_i, cur_j) > 5) cout << "<█>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 5) cout << "<■>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 4) cout << "<□>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 3) cout << "<▪>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 2) cout << "<▫>" << endl << endl;
	else cout << "< >" << endl << endl;

	showField(session, cur_i, cur_j, false);

	cout << endl << endl << "[W] - Поставить стену" << endl << "[2]-[5] - Сложность клеток" << endl <<
		"[F] - Создать дружественного робота" << endl << "[E] - Создать вражеского робота" << endl <<
		"[G] - Создать завод роботов" << endl << "[D] - Удалить объект";
	cout << endl << "[ESC] - Назад";
}
void ConsoleView::showFieldCells(GameSession& session, unsigned char cur_i, unsigned char cur_j) {
	Field* field = session.getField();
	cout << "============[Выберите клетку]============" << endl << endl;
	cout << "Статус клетки: ";

	if (field->getCellType(cur_i, cur_j) >= KeyWords::CELL_FACTORY_TL && field->getCellType(cur_i, cur_j) <= KeyWords::CELL_FACTORY_BR) {
		switch (field->getCellType(cur_i, cur_j)) {
		case 30: cout << "<┌>" << endl << endl; break;
		case 31: cout << "<┐>" << endl << endl; break;
		case 32: cout << "<└>" << endl << endl; break;
		case 33: cout << "<┘>" << endl << endl; break;
		}
	}
	else if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT) { //Robot
		if (field->getCellType(cur_i, cur_j) == KeyWords::CELL_ROBOT && field->getRobot(cur_i, cur_j) == session.getPlayer()) cout << "<\033[34m▲\033[0m>" << endl << endl;
		else if (field->getRobot(cur_i, cur_j)->isFriend()) cout << "<\033[32m◊\033[0m>" << endl << endl;
		else cout << "<\033[31m◊\033[0m>" << endl << endl;
	}
	else if (field->getPassibility(cur_i, cur_j) > 5) cout << "<█>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 5) cout << "<■>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 4) cout << "<□>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 3) cout << "<▪>" << endl << endl;
	else if (field->getPassibility(cur_i, cur_j) == 2) cout << "<▫>" << endl << endl;
	else cout << "< >" << endl << endl;

	showField(session, cur_i, cur_j, true);
	cout << endl << endl << "[ESC] - Назад";
}
void ConsoleView::upgradeMenu(GameSession& session, unsigned char chosed_index) {
	cout << "Поздравляем! Вы получили ранг [" << session.getPlayer()->getRank() << "]!" << endl;
	cout << "Выберите награду:" << endl;
	if (session.getUniqueAbs().size()) cout << "[Получить способность]";
	else cout << "[Вы уже получили все способности!]";
	if (!chosed_index) cout << " <<";
	cout << endl;
	cout << "[Улучшить способность]"; if (chosed_index) cout << " <<";
	return;
}
void ConsoleView::showUniqueAbs(GameSession& session, unsigned char chosed_index) {
	vector<unique_ptr<Ability>> abilities = session.getUniqueAbs();
	cout << "Выберите способность для получения:" << endl;
	for (size_t i = 0; i < abilities.size(); i++) {
		string name;
		switch (abilities[i]->getType()) {
		case AbilityType::FarHit: name = "Дальний удар"; break;
		case AbilityType::Healing: name = "Лечение"; break;
		case AbilityType::HitAround: name = "Удар вокруг"; break;
		case AbilityType::Teleportation: name = "Телепортация"; break;
		}
		cout << "[" << name << "]"; if (chosed_index == i) cout << " <<";
		cout << endl;
	}
}

void ConsoleView::showStartMenu(unsigned char chosed_index) {
	cout << "============[ГЛАВНОЕ МЕНЮ]============" << endl << endl;
	cout << "  [Новая игра: Фиксированные уровни]";	if (chosed_index == 0) cout << " <<"; cout << endl;
	cout << "  [Новая игра: Случайные уровни (3)]";	if (chosed_index == 1) cout << " <<"; cout << endl;
	cout << "  [Новая игра: Бесконечный режим]";	if (chosed_index == 2) cout << " <<"; cout << endl;
	cout << "  [Загрузить существующую игру]";		if (chosed_index == 3) cout << " <<"; cout << endl;
	cout << endl << "[ESC] - Выход" << endl;
}
void ConsoleView::showLoadError() const {
	cout << endl << "\033[31mОшибка загрузки: файл сохранения отсутствует или повреждён!\033[0m";
}
void ConsoleView::showConfigWarning() const {
	cout << "\033[33mВнимание: файл controls.txt некорректен! Установлено управление по умолчанию.\033[0m\n\n";
}

void ConsoleView::showDifficultyMenu(unsigned char chosed_index) const {
	cout << "==========[ВЫБОР СЛОЖНОСТИ]===========" << endl << endl;
	cout << "  [Лёгкая (базовые враги, без модификаторов)]";	if (chosed_index == 0) cout << " <<"; cout << endl;
	cout << "  [Средняя (+1 ранг врагов, 1 модификатор)]";		if (chosed_index == 1) cout << " <<"; cout << endl;
	cout << "  [Сложная (+2 ранга врагов, 2 модификатора)]";	if (chosed_index == 2) cout << " <<"; cout << endl;
	cout << endl << "[ESC] - Назад" << endl;
}