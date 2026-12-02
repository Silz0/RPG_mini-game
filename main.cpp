#include "Player.h"
#include "Main_menu.h"
#include "Map.h"

#include <iostream>
#include <string>
#include <windows.h>

int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	const char* MapLevel_1[] = {
		{ "############" },
		{ "#P...#.....#" },
		{ "#.#..#..M..#" },
		{ "#.#.....#..#" },
		{ "#...I##....#" },
		{ "##.....#...#" },
		{ "#..M......E#" },
		{ "############" }

	};

	int action;
	action = main_menu();
	Player hero = create_player();

	std::cout << "\n===== Персонаж =====\n";
	std::cout << "\nИмя: " << hero.name;
	std::cout << "\nУровень: " << hero.level;
	std::cout << "\nОпыт: " << hero.experience;
	std::cout << "\nЗдоровье: " << hero.health << '/' << hero.max_health;
	std::cout << "\nУрон: " << hero.attack;
	std::cout << "\nЗащита: " << hero.defense;
	std::cout << "\nx: " << hero.x;
	std::cout << "\ny: " << hero.y;
	std::cout << "\n\n===== Карта =====\n\n";

	if (action == 1)
	{
		MapTemplate currentLevel{ (const char**)MapLevel_1 };
		Map activeGameMap{ nullptr, 0, 0 };

		freeGameMapMemory(activeGameMap);
		activeGameMap = creatingNewMap(currentLevel);
		printMap(activeGameMap);
	}
}
