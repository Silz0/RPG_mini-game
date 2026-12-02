#pragma once

#include <vector>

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

Monsters creatingNewMonsters(const int& what_level_now);