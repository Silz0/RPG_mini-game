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
	int max_health;
	int attack;
	int protection;
	int experience;
};

struct Monster_and_Player
{
	Monster monster;
	Player player;
};

Monsters creatingNewMonsters(const int& what_level_now);
int player_on_monster(const Player& player, const Monsters& monsters);
Monster_and_Player battleWithMonster(const Player& player, const Monster* monster, const int& what_level_now);

void player_attack(const Player& fightPlayer, Monster_to_attack& levelMonster);
void monster_attack(int& action, Player& fightPlayer, const Monster_to_attack& levelMonster);
