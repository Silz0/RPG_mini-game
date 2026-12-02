#include "Player.h"
#include "Main_menu.h"
#include "Map.h"
#include "Monsters.h"
#include "Inventory.h"

#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>
#include <vector>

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
		Monsters monsters;
		Monster* monster_to_attack = nullptr;

		monsters = creatingNewMonsters(what_level_now);
		currentLevel = creatingNewCurrentLevel(what_level_now, hero);
		oldGameMap = creatingNewMap(currentLevel);
		gameMap = copyGameMap(oldGameMap);
		freeMapMemory(oldGameMap);
		printMap(gameMap);

		for (int i = 0; i < 50; ++i) 
		{	
			hero = playerMovement(hero);

			oldGameMap = copyGameMap(gameMap);
			freeMapMemory(gameMap);
			gameMap = creatingNewMapOnCopy(oldGameMap, hero, monsters);
			hero = correctionPlayerPosition(hero, oldGameMap);
			if (player_on_monster(hero, monsters) >= 0)
			{
				monster_to_attack = &monsters.monsters[player_on_monster(hero, monsters)];
				battleWithMonster(hero, monster_to_attack, what_level_now);
			}
			freeMapMemory(oldGameMap);
			printMap(gameMap);
		}
	}
}
