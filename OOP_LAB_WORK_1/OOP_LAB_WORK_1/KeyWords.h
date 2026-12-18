#ifndef KEYWORDS_H
#define KEYWORDS_H

enum class AbilityType {
	HitAround,
	FarHit,
	Healing,
	Teleportation
};

enum class StatusType {
	SlowMotion,
	OverLoad,
	Burning,
	Shield
};

namespace KeyWords {
	//GAME CONSTANTS
	inline constexpr unsigned char LEVEL_EASY = 0;
	inline constexpr unsigned char LEVEL_NORMAL = 1;
	inline constexpr unsigned char LEVEL_HARD = 2;

	inline constexpr unsigned char EXIT_TO_MENU = 0;
	inline constexpr unsigned char GAME_WIN = 1;
	inline constexpr unsigned char GAME_RESTART = 2;
	inline constexpr unsigned char GAME_LOAD = 3;

	inline constexpr char DIR_UP = 0;
	inline constexpr char DIR_DOWN = 1;
	inline constexpr char DIR_LEFT = 2;
	inline constexpr char DIR_RIGHT = 3;

    inline constexpr char DIDNT_MOVE = 0;
    inline constexpr char COMPLETED_MOVE = 1;
    inline constexpr char DID_INTERACT = 2;
    inline constexpr char HAS_ANOTHER_MOVE = 3;

    inline constexpr char DEFAULT = 0;
    inline constexpr char PLACEMENT_ERROR = 1;
    inline constexpr char LEVEL_LOSE = 2;
    inline constexpr char LEVEL_WIN = 3;
    inline constexpr char LIMIT_GAME_REACHED = 4;

	inline constexpr unsigned char CELL_EMPTY = 1;
	inline constexpr unsigned char CELL_ROBOT = 2;
	inline constexpr unsigned char CELL_FACTORY = 3;
	inline constexpr unsigned char CELL_FACTORY_TL = 30;
	inline constexpr unsigned char CELL_FACTORY_TR = 31;
	inline constexpr unsigned char CELL_FACTORY_BL = 32;
	inline constexpr unsigned char CELL_FACTORY_BR = 33;

	inline constexpr bool INTERACT_KILL = true;
	inline constexpr bool MOVE_UPGRADE = true;

	inline constexpr size_t DIRECTIONS_AMOUNT = 4;
	inline constexpr size_t ABILITIES_AMOUNT = 4;
	inline constexpr size_t STATUSES_AMOUNT = 4;

	//KEYBOARD
	inline constexpr wint_t KEY_0 = 48;
	inline constexpr wint_t KEY_1 = 49;
	inline constexpr wint_t KEY_2 = 50;
	inline constexpr wint_t KEY_3 = 51;
	inline constexpr wint_t KEY_4 = 52;
	inline constexpr wint_t KEY_5 = 53;
	inline constexpr wint_t KEY_6 = 54;
	inline constexpr wint_t KEY_7 = 55;
	inline constexpr wint_t KEY_8 = 56;
	inline constexpr wint_t KEY_9 = 57;

	inline constexpr wint_t KEY_ESC = 27;
	inline constexpr wint_t KEY_BACKSPACE = 8;
	inline constexpr wint_t KEY_ENTER = 13;
	inline constexpr wint_t KEY_UP = 72;
	inline constexpr wint_t KEY_DOWN = 80;
	inline constexpr wint_t KEY_LEFT = 75;
	inline constexpr wint_t KEY_RIGHT = 77;

	inline constexpr wint_t KEY_ENG_O = 'O';
	inline constexpr wint_t KEY_ENG_LITTLE_O = 'o';
	inline constexpr wint_t KEY_RUS_O = 1065;
	inline constexpr wint_t KEY_RUS_LITTLE_O = 1097;

	inline constexpr wint_t KEY_ENG_E = 'E';
	inline constexpr wint_t KEY_ENG_LITTLE_E = 'e';
	inline constexpr wint_t KEY_RUS_E = 1059;
	inline constexpr wint_t KEY_RUS_LITTLE_E = 1091;

	inline constexpr wint_t KEY_ENG_R = 'R';
	inline constexpr wint_t KEY_ENG_LITTLE_R = 'r';
	inline constexpr wint_t KEY_RUS_R = 1050;
	inline constexpr wint_t KEY_RUS_LITTLE_R = 1082;

	inline constexpr wint_t KEY_ENG_S = 'S';
	inline constexpr wint_t KEY_ENG_LITTLE_S = 's';
	inline constexpr wint_t KEY_RUS_S = 1067;
	inline constexpr wint_t KEY_RUS_LITTLE_S = 1099;

	inline constexpr wint_t KEY_ENG_W = 'W';
	inline constexpr wint_t KEY_ENG_LITTLE_W = 'w';
	inline constexpr wint_t KEY_RUS_W = 1062;
	inline constexpr wint_t KEY_RUS_LITTLE_W = 1094;

	inline constexpr wint_t KEY_ENG_F = 'F';
	inline constexpr wint_t KEY_ENG_LITTLE_F = 'f';
	inline constexpr wint_t KEY_RUS_F = 1040;
	inline constexpr wint_t KEY_RUS_LITTLE_F = 1072;

	inline constexpr wint_t KEY_ENG_G = 'G';
	inline constexpr wint_t KEY_ENG_LITTLE_G = 'g';
	inline constexpr wint_t KEY_RUS_G = 1055;
	inline constexpr wint_t KEY_RUS_LITTLE_G = 1087;

	inline constexpr wint_t KEY_ENG_D = 'D';
	inline constexpr wint_t KEY_ENG_LITTLE_D = 'd';
	inline constexpr wint_t KEY_RUS_D = 1057;
	inline constexpr wint_t KEY_RUS_LITTLE_D = 1089;

	inline constexpr wint_t KEY_ENG_T = 'T';
	inline constexpr wint_t KEY_ENG_LITTLE_T = 't';
	inline constexpr wint_t KEY_RUS_T = 1045;
	inline constexpr wint_t KEY_RUS_LITTLE_T = 1077;

	inline constexpr wint_t KEY_ENG_Y = 'Y';
	inline constexpr wint_t KEY_ENG_LITTLE_Y = 'y';
	inline constexpr wint_t KEY_RUS_Y = 1053;
	inline constexpr wint_t KEY_RUS_LITTLE_Y = 1085;

	inline constexpr wint_t KEY_ENG_U = 'U';
	inline constexpr wint_t KEY_ENG_LITTLE_U = 'u';
	inline constexpr wint_t KEY_RUS_U = 1043;
	inline constexpr wint_t KEY_RUS_LITTLE_U = 1075;

	inline constexpr wint_t KEY_ENG_I = 'I';
	inline constexpr wint_t KEY_ENG_LITTLE_I = 'i';
	inline constexpr wint_t KEY_RUS_I = 1064;
	inline constexpr wint_t KEY_RUS_LITTLE_I = 1096;

	inline constexpr wint_t KEY_ENG_L = 'L';
	inline constexpr wint_t KEY_ENG_LITTLE_L = 'l';
	inline constexpr wint_t KEY_RUS_L = 1044;
	inline constexpr wint_t KEY_RUS_LITTLE_L = 1076;

	inline constexpr wint_t KEY_ENG_K = 'K';
	inline constexpr wint_t KEY_ENG_LITTLE_K = 'k';
	inline constexpr wint_t KEY_RUS_K = 1051;
	inline constexpr wint_t KEY_RUS_LITTLE_K = 1083;
}

struct DifficultyConfig {
	unsigned char level = KeyWords::LEVEL_EASY;
	unsigned enemy_rank_bonus = 0;
	bool one_ability_per_turn = false;
	bool random_status_each_turn = false;
	bool keep_statuses_next_lvl = false;
	bool forbid_ability_upgrade = false;
};

#endif