#pragma once

#include <string>


struct Player {
	std::string name;
	int level;
	int experience;
	int health;
	int maxHealth;
	int attack;
	int defense;
	int x;
	int y;
};

Player create_player();
Player playerMovement(const Player& player, const char& pressed_key);
int playerStatsInterface(const Player& player);
Player playerStartingPosition(const Player& player);
Player playerLevelCalculation(const Player& player);