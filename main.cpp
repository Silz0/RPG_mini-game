#include "Player.h"
#include "Menu.h"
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

	int what_level_now = 1;
	int action = mainMenu();
	Player hero = create_player();

	if (action == 1)
	{
		MapTemplate currentLevel;
		Map gameMap;

		Map oldGameMap;
		Player oldHero;

		MapMonsters monsters;
		MapItems items;

		MapMonster* monster_to_attack = nullptr;
		Monster_and_Player monster_and_player;

		monsters = creatingNewMonsters(what_level_now);
		items = creatingNewItems(what_level_now);
		currentLevel = creatingNewCurrentLevel(what_level_now, hero);

		oldGameMap = creatingNewMap(currentLevel);
		gameMap = copyGameMap(oldGameMap);
		freeMapMemory(oldGameMap);
		printMap(gameMap);

		for (int i = 0; i < 50; ++i)
		{
			oldHero = hero;
			oldGameMap = copyGameMap(gameMap);

			char pressed_key = which_key_pressed();
			if (pressed_key == 'E')
			{
				gameMenu();
			}
			else
			{

				hero = playerMovement(hero, pressed_key);
			}

			freeMapMemory(gameMap);
			system("cls");

			gameMap = creatingNewMapOnCopy(oldGameMap, hero, monsters);
			hero = correctionPlayerPosition(hero, oldGameMap);

			// вместо int переписать на enum
			Position player_on = what_player_on(hero, monsters, items, gameMap);
			if (player_on == Monster)
			{
				MapMonster what_monster = player_on_monster(hero, monsters);

				monster_to_attack = &what_monster;
				monster_and_player = battleWithMonster(hero, monster_to_attack, what_level_now);

				monsters.monster[what_monster] = monster_and_player.monster;
				hero = monster_and_player.player;
				+
			}
			else if (player_on == Item)
			{
				MapItem what_item_index = player_on_item(hero, items);


				std::cout << '\n' << "Предмет взят" << '\n';

			}
			else if (player_on == Exit)
			{

			}

			freeMapMemory(oldGameMap);
			printMap(gameMap);
		}
	}
}
