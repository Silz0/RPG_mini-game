#pragma once
#include "Player.h"

#include <vector>
#include <string>
#include <map>

struct MapMonster
{
	int x;
	int y;
	bool alive;
};

struct Monster
{
	std::string name;
	int health;
	int maxHealth;
	int attack;
	int defense;
	int experience;
};

struct MapMonsters
{
	std::vector<MapMonster> monster{3};
};

struct Monster_and_Player
{
	MapMonster monster;
	Player player;
};

const std::map<int, Monster> MONSTER_TEMPLATES =
{
	{ 1,{ "Крыса", 24, 24, 8, 1, 20 } },
	{ 2,{ "Скелет", 40, 40, 11, 2, 30 } },
	{ 3,{ "Страж", 55, 55, 14, 3, 35 } }
};

MapMonsters creatingNewMonsters(const int& what_level_now);

Monster_and_Player battleWithMonster(const Player& player, const MapMonster* monster, const int& what_level_now);

void player_attack(const int& action, const Player& fightPlayer, Monster& levelMonster);
void monster_attack(const int& action, Player& fightPlayer, const Monster& levelMonster);
