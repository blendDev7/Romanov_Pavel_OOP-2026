#include <fstream>
#include "FixedLevelsStrategy.h"
#include "StatusFactory.h"

using namespace std;

bool FixedLevelsStrategy::validateFile(unsigned& out_total) const {
	ifstream in(file);
	string header;
	unsigned count, w, h, spawn_x, spawn_y, n, x, y, val;
	if (!(in >> header >> count) || header != "START" || count == 0) return false;

	for (unsigned cur = 1; cur <= count; cur++) {
		if (!(in >> w >> h >> spawn_x >> spawn_y)) return false;
		if (w < 5 || w > 100 || h < 5 || h > 100 || spawn_x >= w || spawn_y >= h) return false;

		if (!(in >> n)) return false;
		for (unsigned k = 0; k < n; k++) {
			if (!(in >> x >> y >> val) || x >= w || y >= h || val < 1 || val > 6) return false;
		}
		if (!(in >> n)) return false;
		for (unsigned k = 0; k < n; k++) {
			if (!(in >> x >> y >> val) || x >= w || y >= h || val == 0) return false;
		}
		if (!(in >> n)) return false;
		for (unsigned k = 0; k < n; k++) {
			if (!(in >> x >> y >> val) || x >= w || y >= h) return false;
		}
	}
	string footer;
	if (!(in >> footer) || footer != "END") return false;

	out_total = count;
	return true;
}

FixedLevelsStrategy::FixedLevelsStrategy(const string& _file) : file(_file) {
	if (!validateFile(total)) {
		ofstream out(file);
		out << "START\n2\n"
			<< "12 8 2 4\n1\n5 4 6\n2\n9 2 1\n9 6 1\n1\n4 4 3\n"
			<< "15 10 1 5\n2\n6 4 6\n6 5 6\n3\n12 2 2\n12 5 3\n12 8 2\n2\n4 5 0\n8 3 2\n"
			<< "END\n";
		total = 2;
	}
}

void FixedLevelsStrategy::generate(GameSession& session, unsigned lvl) {
	ifstream in(file);
	string header;
	unsigned count, w, h, spawn_x, spawn_y, n, x, y, val;
	if (!(in >> header >> count) || header != "START" || lvl > count) return;

	for (unsigned cur = 1; cur <= lvl; cur++) {
		if (!(in >> w >> h >> spawn_x >> spawn_y)) return;
		if (w < 5 || w > 100 || h < 5 || h > 100 || spawn_x >= w || spawn_y >= h) return;
		if (cur == lvl) {
			session.setFieldWidth(w); session.setFieldHeight(h);
			session.setPlayerSpawnX(spawn_x); session.setPlayerSpawnY(spawn_y);
			session.clearFieldForLevel();
		}
		if (!(in >> n)) return;
		for (unsigned k = 0; k < n; k++) {
			if (!(in >> x >> y >> val) || x >= w || y >= h || val < 1 || val > 6) return;
			if (cur == lvl) session.getField()->setPassibility(val, y, x);
		}
		if (!(in >> n)) return;
		for (unsigned k = 0; k < n; k++) {
			if (!(in >> x >> y >> val) || x >= w || y >= h || val == 0) return;
			if (cur == lvl) session.spawnEnemy(x, y, val);
		}
		if (!(in >> n)) return;
		for (unsigned k = 0; k < n; k++) {
			if (!(in >> x >> y >> val) || x >= w || y >= h) return;
			if (cur == lvl) {
				StatusType status = static_cast<StatusType>(val % KeyWords::STATUSES_AMOUNT);
				session.getField()->setCellStatus(StatusFactory::create(status), y, x);
			}
		}
	}
}