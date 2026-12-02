#include "Monsters.h"

#include <vector>
#include <iostream>

Monsters creatingNewMonsters(const int &what_level_now)
{
	Monsters newMonsters;

	switch (what_level_now)
	{
	case 1:
		newMonsters.monsters[0].x = 8;
		newMonsters.monsters[0].y = 2;

		newMonsters.monsters[1].x = 3;
		newMonsters.monsters[1].y = 6;
		break;

	case 2:
		newMonsters.monsters[0].x = 10;
		newMonsters.monsters[0].y = 2;

		newMonsters.monsters[1].x = 4;
		newMonsters.monsters[1].y = 7;
		break;

	case 3:
		newMonsters.monsters[0].x = 8;
		newMonsters.monsters[0].y = 2;

		newMonsters.monsters[1].x = 4;
		newMonsters.monsters[1].y = 6;

		newMonsters.monsters[2].x = 11;
		newMonsters.monsters[2].y = 10;
		newMonsters.monsters[2].alive = true;
		break;

	default:
		std::cout << "\nОшибка! неверное значение уровня.\n";
		break;
	}
	newMonsters.monsters[0].alive = false;
	newMonsters.monsters[1].alive = true;

	return newMonsters;
}