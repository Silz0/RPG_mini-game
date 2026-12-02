#pragma once
#include "Player.h"

#include <vector>
#include <string>
#include <map>

struct Monster
{
	int monsterId;
	int x;
	int y;
	bool alive;
};

struct MapMonster
{
	int id;
	std::string name;
	int health;
	int maxHealth;
	int attack;
	int defense;
	int experience;
};

struct Monsters
{
	std::vector<Monster> monster{3};
};

struct Monster_and_Player
{
	Monster monster;
	Player player;
};

const std::map<int, Monster> MONSTER_TEMPLATES =
{
	{ 1,{ "Крыса",  0, 0, true, 24, 24,  8, 1, 20 } },
	{ 2,{ "Скелет", 0, 0, true, 40, 40, 11, 2, 30 } },
	{ 3,{ "Страж",  0, 0, true, 55, 55, 14, 3, 35 } }
};

Monsters creatingNewMonsters(const int& what_level_now);
int player_on_monster(const Player& player, const Monsters& monsters);

Monster_and_Player battleWithMonster(const Player& player, const Monster* monster, const int& what_level_now);

void player_attack(const int& action, const Player& fightPlayer, Monster& levelMonster);
void monster_attack(const int& action, Player& fightPlayer, const Monster& levelMonster);
