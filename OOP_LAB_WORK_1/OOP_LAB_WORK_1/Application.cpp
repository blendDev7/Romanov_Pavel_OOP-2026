#include "Application.h"
#include "Game.h"
#include "KeyWords.h"

#include "FixedLevelsStrategy.h"
#include "RandomLevelsStrategy.h"
#include "EndlessStrategy.h"

void Application::run() {
	unsigned char chosed_index = 0;

	while (true) {
		view.clearScreen();
		if (input.hasConfigWarning()) view.showConfigWarning();
		view.showStartMenu(chosed_index);

		switch (input.readCommand()) {
		case GameCommand::BackOrExit:
			return;
		case GameCommand::MoveUp:
			chosed_index = (chosed_index == 0) ? 3 : chosed_index - 1;
			break;
		case GameCommand::MoveDown:
			chosed_index = (chosed_index == 3) ? 0 : chosed_index + 1;
			break;
		case GameCommand::EndTurn:
			input.clearConfigWarning();
			switch (chosed_index) {
			case 0: {
				if (int d = chooseDifficulty(); d >= KeyWords::LEVEL_EASY) {
					Game<FixedLevelsStrategy> game(view, input, save_sys);
					if (game.startNew(d)) runLoadedGame();
				} break;
			}
			case 1: {
				if (int d = chooseDifficulty(); d >= KeyWords::LEVEL_EASY) {
					Game<RandomLevelsStrategy<3>> game(view, input, save_sys);
					if (game.startNew(d)) runLoadedGame();
				} break;
			}
			case 2: {
				if (int d = chooseDifficulty(); d >= KeyWords::LEVEL_EASY) {
					Game<EndlessStrategy> game(view, input, save_sys);
					if (game.startNew(d)) runLoadedGame();
				} break;
			}
			case 3: {
				runLoadedGame();
				break;
			}
			}
			break;
		default: break;
		}
	}
}

int Application::chooseDifficulty() {
	unsigned char idx = 0;
	while (true) {
		view.clearScreen();
		view.showDifficultyMenu(idx);
		switch (input.readCommand()) {
		case GameCommand::BackOrExit: return -1;
		case GameCommand::MoveUp:     idx = (idx == 0) ? 2 : idx - 1; break;
		case GameCommand::MoveDown:   idx = (idx == 2) ? 0 : idx + 1; break;
		case GameCommand::EndTurn:    return idx;
		default: break;
		}
	}
}

void Application::runLoadedGame() {
	bool load_requested = true;
	while (load_requested) {
		load_requested = false;
		int mode = save_sys.peekMode();
		bool ok = false;
		if (mode == 1) { Game<FixedLevelsStrategy> game(view, input, save_sys); ok = game.startLoaded(load_requested); }
		else if (mode == 2) { Game<RandomLevelsStrategy<3>> game(view, input, save_sys); ok = game.startLoaded(load_requested); }
		else if (mode == 3) { Game<EndlessStrategy> game(view, input, save_sys); ok = game.startLoaded(load_requested); }
		if (!ok) {
			view.showLoadError();
			input.readRawKey();
		}
	}
}