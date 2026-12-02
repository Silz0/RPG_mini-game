#pragma once
#include "Player.h"

#include <vector>
#include <string>

struct Monster
{
	int x;
	int y;
	bool alive;
};

struct Monsters
{
	std::vector<Monster> monsters{3};
};

struct Monster_to_attack
{
	std::string name;
	int health;
	int attack;
	int protection;
	int experience;
};

Monsters creatingNewMonsters(const int& what_level_now);
int player_on_monster(const Player& player, const Monsters& monsters);
void battleWithMonster(const Player& player, const Monster* monster, const int& what_level_now);