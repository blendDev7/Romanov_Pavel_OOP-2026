#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <iostream>

#include "GameSession.h"
#include "ConsoleView.h"
#include "InputSystem.h"
#include "SaveSystem.h"

class Ability;

using namespace std;

class GameController {
    GameSession& session;
    ConsoleView& view;
    InputSystem& input_sys;
    SaveSystem& save_sys;

    void input(const char* text, unsigned char& var, unsigned char _length, unsigned char min, unsigned char max);

public:
    GameController(GameSession& _session, ConsoleView& _view, InputSystem& _input, SaveSystem& _save_sys)
        : session(_session), view(_view), input_sys(_input), save_sys(_save_sys) {}

    char run();

    void configuration_mode();
    void settings_mode();
    void chooseFirstAbility();
    bool selectAbilityMode();
    void rankUpgrade();

    pair<char, char> selectFieldCell(unsigned char chosed_index);
};


#endif