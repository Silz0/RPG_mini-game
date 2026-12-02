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

	if (action == 1)
	{
		MapTemplate currentLevel(nullptr, 0, 0, 0, 0 );
		Map gameMap{ nullptr, 0, 0, 0, 0 };
		Map oldGameMap{ nullptr, 0, 0, 0, 0 };
		Monsters monsters;
		Monster* monster_to_attack = nullptr;
		Monster_and_Player monster_and_player;
		int what_monster;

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
			system("cls");
			gameMap = creatingNewMapOnCopy(oldGameMap, hero, monsters);
			hero = correctionPlayerPosition(hero, oldGameMap);

			what_monster = player_on_monster(hero, monsters);
			if (what_monster >= 0)
			{
				monster_to_attack = &monsters.monsters[player_on_monster(hero, monsters)];
				monster_and_player = battleWithMonster(hero, monster_to_attack, what_level_now);
				monsters.monsters[what_monster] = monster_and_player.monster;
				hero = monster_and_player.player;
			}
			freeMapMemory(oldGameMap);
			printMap(gameMap);
		}
	}
}
