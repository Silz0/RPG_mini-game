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

	int what_level_now = 3;
	int action = mainMenu();
	Player hero = create_player();

	if (action == 1)
	{
		MapTemplate currentLevel;
		Map gameMap;
		Map oldGameMap;

		MapMonsters monsters;
		MapItems items;

		Inventory inventory;
		inventory.item[0] = ITEMS_TEMPLATES.at(1);
		inventory.item[1] = ITEMS_TEMPLATES.at(3);

		std::string errors = "";

		monsters = creatingNewMonsters(what_level_now, errors);
		items = creatingNewItems(what_level_now);
		currentLevel = creatingNewCurrentLevel(what_level_now, hero, errors);

		oldGameMap = creatingNewMap(currentLevel);
		
		gameMap = copyGameMap(oldGameMap);

		freeMapMemory(oldGameMap);
		printMap(gameMap);
		for (int i = 0; i < 300; ++i)
		{
			oldGameMap = copyGameMap(gameMap);

			bool is_movement_key_not_pressed = true;
			char pressed_key = which_key_pressed();
			if (pressed_key == 'E')
			{
				gameMenu();
			}
			else if (pressed_key == 'I')
			{
				inventory = positionItemCorrection(inventory);
				Inventory_Player_and_usedItem inventory_player = inventoryInterface(inventory, hero, errors);
				inventory = inventory_player.inventory;
				hero = inventory_player.player;
			}
			else if (pressed_key == 'C')
			{
				playerStatsInterface(hero);
			}
			else
			{
				hero = playerMovement(hero, pressed_key);
				is_movement_key_not_pressed = false;
			}
			system("cls");

			freeMapMemory(gameMap);

			Map_Player map_player = creatingNewMapOnCopy(oldGameMap, hero, monsters, items, inventory, errors, is_movement_key_not_pressed);
			gameMap = map_player.gameMap;
			hero = map_player.player;

			Position player_on = what_player_on(hero, monsters, items, gameMap);
			if (player_on == Position::Monster)
			{
				int what_monster_index = player_on_monster(hero, monsters);

				Monster_Player_Inventory monster_player_inventory = battleWithMonster(hero, monsters.monster[what_monster_index], inventory, what_level_now);
				monsters.monster[what_monster_index] = monster_player_inventory.monster;
				hero = monster_player_inventory.player;
				inventory = monster_player_inventory.inventory;
			}
			else if (player_on == Position::Item)
			{
				int what_item_index = player_on_item(hero, items);

				MapItem_Item mapItem_item = addingItemToInventory(items.item[what_item_index], what_level_now);
				items.item[what_item_index] = mapItem_item.itemOnMap;

				inventory = positionItemCorrection(inventory);
				inventory.item[1] = mapItem_item.item;
			}
			else if (player_on == Position::Exit)
			{
				what_level_now += 1;

				freeMapMemory(oldGameMap);
				freeMapMemory(gameMap);

				monsters = creatingNewMonsters(what_level_now, errors);
				items = creatingNewItems(what_level_now);
				currentLevel = creatingNewCurrentLevel(what_level_now, hero, errors);

				hero = playerStartingPosition(hero);
				
				oldGameMap = creatingNewMap(currentLevel);

				gameMap = copyGameMap(oldGameMap);

			}
			freeMapMemory(oldGameMap);
			printMap(gameMap);

			std::cout << errors;
			errors = "";
		}
	}
}
