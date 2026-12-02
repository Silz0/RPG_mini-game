#pragma once

#include <string>


struct Player {
	std::string name;
	int level;
	int experience;
	int health;
	int max_health;
	int attack;
	int defense;
	int x;
	int y;
};

Player create_player();
Player playerMovement(const Player& player, const char& pressed_key);