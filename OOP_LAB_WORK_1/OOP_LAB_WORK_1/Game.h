#ifndef GAME_H
#define GAME_H

#include "GameSession.h"
#include "GameController.h"
#include "ConsoleView.h"
#include "SaveSystem.h"

template <typename LevelStrategy>
class Game {
	LevelStrategy strategy;
	GameSession session;
	ConsoleView& view;
	InputSystem& input;
	SaveSystem& save_sys;
	GameController controller;

	unsigned char current_diff = 0;

	bool playLoop() {
		while (true) {
			char code = controller.run();
			if (code == KeyWords::EXIT_TO_MENU) return false;
			if (code == KeyWords::GAME_LOAD) return true;
			if (code == KeyWords::GAME_RESTART) { return startNew(current_diff); }
			if (code == KeyWords::GAME_WIN) {
				if (strategy.hasNext(session.getLevel())) {
					session.setLevel(session.getLevel() + 1);
					session.prepareNextLevel();
					strategy.generate(session, session.getLevel());
				}
				else {
					session.setGameCode(KeyWords::LIMIT_GAME_REACHED);
				}
			}
		}
	}

public:
	Game(ConsoleView& _view, InputSystem& _input, SaveSystem& _save_sys)
		: view(_view), input(_input), save_sys(_save_sys), controller(session, view, input, save_sys) {}

	bool startNew(unsigned char diff = KeyWords::LEVEL_EASY) {
		current_diff = diff;
		view.clearScreen();
		session.setModeId(strategy.getModeId());
		session.setLevel(1);
		session.setGameCode(KeyWords::LEVEL_LOSE);
		session.restart();
		session.setDifficulty(diff);
		strategy.generate(session, 1);
		controller.chooseFirstAbility();
		return playLoop();
	}

	bool startLoaded(bool& switch_to_load) {
		if (!save_sys.load(session)) return false;
		current_diff = session.getDifficulty().level;
		view.clearScreen();
		switch_to_load = playLoop();
		return true;
	}
};

#endif