#include "Player.h"
#include "Main_menu.h"
#include "Map.h"

#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>

int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	int action;
	int what_level_now = 1;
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
		MapTemplate currentLevel(nullptr, 0, 0, 0, 0 );
		Map gameMap{ nullptr, 0, 0, 0, 0 };
		Map oldGameMap{ nullptr, 0, 0, 0, 0 };

		freeMapMemory(gameMap);
		currentLevel = creatingNewCurrentLevel(what_level_now, hero);
		oldGameMap = creatingNewMap(currentLevel);
		gameMap = copyGameMap(oldGameMap);
		printMap(gameMap);

		hero = playerMovement(hero);
		hero = movementCheck(hero, );

		for (int i = 0; i < 20; ++i) 
		{	
			oldGameMap = copyGameMap(gameMap);
			freeMapMemory(gameMap);
			gameMap = creatingNewMapOnCopy(oldGameMap, hero);
			hero.x = gameMap.playerY;
			hero.y = gameMap.playerX;
			freeMapMemory(oldGameMap);
			printMap(gameMap);

			hero = playerMovement(hero);
		}
	}
}
