#include "SaveSystem.h"
#include "AbilityFactory.h"
#include "StatusFactory.h"

#include <fstream>

using namespace std;

void SaveSystem::writeRobot(ofstream& out, Robot& robot) const {
	out << robot.posX() << " " << robot.posY() << " " << robot.isFriend() << " " << robot.getRank() << " "
		<< robot.getHealthPoints() << " " << robot.getMaxHealth() << " " << robot.getAttackPoints() << " "
		<< robot.getEnergy() << " " << robot.getMaxEnergy() << " " << robot.getExpPoints() << " " << robot.getUpgradeExp() << " "
		<< (int)robot.getSpeed() << "\n";
	out << robot.getAbilities().size() << "\n";
	for (const auto& ability : robot.getAbilities()) out << (int)ability->getType() << " " << ability->getLevel() << "\n";
	out << robot.getStatuses().size() << "\n";
	for (const auto& status : robot.getStatuses()) out << (int)status->getType() << " " << status->getValue() << "\n";
}
bool SaveSystem::readRobot(ifstream& in, Robot& robot, int w, int h, Field* const& field_ref) const {
	unsigned pos_x, pos_y, rank, hp, max_hp, attack_points, energy, max_energy, xp, upgrade_xp, speed, count, type, level;
	bool is_friend;
	if (!(in >> pos_x >> pos_y >> is_friend >> rank >> hp >> max_hp >> attack_points >> energy >> max_energy >> xp >> upgrade_xp >> speed)) return false;
	if (pos_x >= (unsigned)w || pos_y >= (unsigned)h || max_hp == 0 || hp > max_hp || energy > max_energy || speed > 255) return false;

	robot.setPosition(pos_x, pos_y); robot.setFriendliness(is_friend); robot.setRank(rank); robot.setMaxHealth(max_hp);
	robot.setHealthPoints(hp); robot.setAttackPoints(attack_points); robot.setMaxEnergy(max_energy); robot.setEnergy(energy);
	robot.setUpgradeExp(upgrade_xp); robot.setExpPoints(xp); robot.setSpeed(static_cast<unsigned char>(speed));

	if (!(in >> count) || count > KeyWords::ABILITIES_AMOUNT) return false;
	for (unsigned k = 0; k < count; k++) {
		if (!(in >> type >> level) || type >= KeyWords::ABILITIES_AMOUNT || level == 0) return false;
		unique_ptr<Ability> ability = AbilityFactory::create(static_cast<AbilityType>(type), robot, field_ref);
		for (unsigned l = 1; l < level; l++) ability->upgrade();
		robot.addAbility(move(ability));
	}

	if (!(in >> count) || count > KeyWords::STATUSES_AMOUNT) return false;
	for (unsigned k = 0; k < count; k++) {
		unsigned val;
		if (!(in >> type >> val) || type >= KeyWords::STATUSES_AMOUNT) return false;
		robot.applyStatus(StatusFactory::create(static_cast<StatusType>(type), &robot, val));
	}
	return true;
}
void SaveSystem::cleanup(Field* new_field, Robot* new_player) const {
	new_field->setCellType(KeyWords::CELL_EMPTY, new_player->posY(), new_player->posX());
	delete new_player;
	delete new_field;
}

int SaveSystem::peekMode() const {
	ifstream in(filename);
	string header;
	int mode = 0;
	if ((in >> header >> mode) && header == "START") return mode;
	return 0;
}

bool SaveSystem::save(GameSession& session) const {
	ofstream out(filename);
	if (!out) return false;

	Field* field = session.getField();
	Robot* player = session.getPlayer();
	unsigned h = field->getHeight();
	unsigned w = field->getWidth();

	out << "START\n";
	out << session.getModeId() << " " << session.getLevel() << " " << w << " " << h << "\n";

	const auto& d = session.getDifficulty();
	out << (int)d.level << " " << d.enemy_rank_bonus << " "
		<< d.one_ability_per_turn << " " << d.random_status_each_turn << " "
		<< d.keep_statuses_next_lvl << " " << d.forbid_ability_upgrade << " "
		<< session.isAbilityUsedThisTurn() << "\n";

	writeRobot(out, *player);
	for (unsigned i = 0; i < h; i++) {
		for (unsigned j = 0; j < w; j++) {
			unsigned char cell_type = field->getCellType(i, j);
			out << (int)cell_type << " " << (int)field->getPassibility(i, j) << " " << field->isConstVisible(i, j) << "\n";
			out << field->getCellStatuses(i, j).size() << "\n";
			for (const auto& s : field->getCellStatuses(i, j)) out << (int)s->getType() << "\n";

			if (cell_type == KeyWords::CELL_ROBOT && field->getRobot(i, j) != player) {
				writeRobot(out, *field->getRobot(i, j));
			}
			else if (cell_type == KeyWords::CELL_FACTORY_TL) {
				Factory* f = field->getFactory(i, j);
				out << f->getInterval() << " " << f->getIteration() << "\n";
			}
		}
	}
	out << "END\n";
	return out.good();
}

bool SaveSystem::load(GameSession& session, bool apply) const {
	ifstream in(filename);
	string header;
	int mode, level, w, h;
	if (!(in >> header >> mode >> level >> w >> h) || header != "START") return false;
	if (w < 5 || w > 100 || h < 5 || h > 100 || level < 1) return false;

	DifficultyConfig d;
	int d_lvl;
	bool ability_used = false;
	if (!(in >> d_lvl >> d.enemy_rank_bonus >> d.one_ability_per_turn
		>> d.random_status_each_turn >> d.keep_statuses_next_lvl >> d.forbid_ability_upgrade
		>> ability_used)) return false;
	d.level = static_cast<unsigned char>(d_lvl);

	Field* new_field = new Field(w, h);
	Robot* new_player = new Robot(0, 0, session.getDefaultSpeed(), true);

	if (!readRobot(in, *new_player, w, h, session.getFieldRef())) { cleanup(new_field, new_player); return false; }
	new_field->setRobot(new_player, new_player->posY(), new_player->posX());
	new_field->setCellType(KeyWords::CELL_ROBOT, new_player->posY(), new_player->posX());

	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			int type, pass;
			bool vis;
			unsigned count, st;
			if (!(in >> type >> pass >> vis >> count) || pass < 1 || pass > 6 || count > 2) { cleanup(new_field, new_player); return false; }
			new_field->setPassibility(pass, i, j);
			new_field->setConstVisibility(vis, i, j);

			for (unsigned k = 0; k < count; k++) {
				if (!(in >> st) || st >= KeyWords::STATUSES_AMOUNT) { cleanup(new_field, new_player); return false; }
				new_field->setCellStatus(StatusFactory::create(static_cast<StatusType>(st)), i, j);
			}

			if (type == KeyWords::CELL_ROBOT && !(i == (int)new_player->posY() && j == (int)new_player->posX())) {
				Robot* bot = new Robot(j, i, session.getDefaultSpeed(), false);
				if (!readRobot(in, *bot, w, h, session.getFieldRef())) { delete bot; cleanup(new_field, new_player); return false; }
				new_field->setRobot(bot, i, j);
				new_field->setCellType(KeyWords::CELL_ROBOT, i, j);
			}
			else if (type == KeyWords::CELL_FACTORY_TL) {
				unsigned interval, iter;
				if (!(in >> interval >> iter) || i >= h - 1 || j >= w - 1) { cleanup(new_field, new_player); return false; }
				Factory* factory = new Factory(j, i, interval);
				factory->setIteration(iter);
				new_field->setFactory(factory, i, j);
				new_field->setCellType(KeyWords::CELL_FACTORY_TL, i, j);
			}
			else if (type >= KeyWords::CELL_FACTORY_TR && type <= KeyWords::CELL_FACTORY_BR) {
				new_field->setCellType(type, i, j);
			}
		}
	}

	string footer;
	if (!(in >> footer) || footer != "END") { cleanup(new_field, new_player); return false; }

	if (!apply) {
		cleanup(new_field, new_player);
		return true;
	}

	session.setDifficultyConfig(d);
	session.setAbilityUsedThisTurn(ability_used);
	session.applyLoadedState(mode, level, w, h, new_player, new_field);
	return true;
}