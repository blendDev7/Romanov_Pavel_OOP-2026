#ifndef CONSOLE_VIEW_H
#define CONSOLE_VIEW_H

#include "GameSession.h"

class Ability;
class Status;

struct KeyHints {
    char ability = 'O';
    char restart = 'R';
    char config = 'E';
    char settings = 'S';
    char mode0 = 'T', mode1 = 'Y', mode2 = 'U', mode3 = 'I';
    char save = 'L';
    char load = 'K';
};

class ConsoleView {
public:
    void showText(const char* text);
    void clearScreen();
    void showMainKeys(const KeyHints& keys = {}) const;
    void showField(GameSession& session, int cursor_i = -1, int cursor_j = -1, bool vision_flag = true, unsigned char mode = 0) const;
    void showChars(Robot& robot) const;
    void showAbilities(GameSession& session) const;
    void showAbilityChose(GameSession& session, unsigned char chosed_index) const;
    void showPlayersAbilities(GameSession& session, unsigned char chosed_index) const;
    void showPlayersStatuses(GameSession& session) const;
    void showRobotsStatus(GameSession& session) const;
    void showMenu(GameSession& session) const;
    void showSettings(GameSession& session, unsigned char cur_index) const;
    void showConfiguration(GameSession& session, unsigned cur_i, unsigned cur_j) const;
    void showFieldCells(GameSession& session, unsigned char cur_i, unsigned char cur_j);
    void upgradeMenu(GameSession& session, unsigned char chosed_index); 
    void showUniqueAbs(GameSession& session, unsigned char chosed_index);

    void showStartMenu(unsigned char chosed_index);
    void showLoadError() const;
    void showConfigWarning() const;

    void showDifficultyMenu(unsigned char chosed_index) const;
};

#endif