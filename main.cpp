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
	int is_pressed_key_Esc_or_I = false;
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

		Inventory inventory;
		inventory.item[0] = ITEMS_TEMPLATES.at(1);
		inventory.item[1] = ITEMS_TEMPLATES.at(3);

		monsters = creatingNewMonsters(what_level_now);
		items = creatingNewItems(what_level_now);
		currentLevel = creatingNewCurrentLevel(what_level_now, hero);

		oldGameMap = creatingNewMap(currentLevel);
		gameMap = copyGameMap(oldGameMap);
		freeMapMemory(oldGameMap);
		printMap(gameMap);

		for (int i = 0; i < 100; ++i)
		{
			oldHero = hero;
			oldGameMap = copyGameMap(gameMap);

			char pressed_key = which_key_pressed();
			if (pressed_key == 'E')
			{
				gameMenu();
				is_pressed_key_Esc_or_I = true;
			}
			else if (pressed_key == 'I')
			{
				Inventory_Player_and_usedItem inventory_player = inventoryInterface(inventory, hero);
				inventory = inventory_player.inventory;
				hero = inventory_player.player;

				is_pressed_key_Esc_or_I = true;

				std::cout << "\n\n0.  ( " << inventory.item[0].name << " : " << inventory.item[0].description << " : " << inventory.item[0].value << " )";
				std::cout << "\n1.  ( " << inventory.item[1].name << " : " << inventory.item[1].description << " : " << inventory.item[1].value << " )\n";

			}
			else
			{
				hero = playerMovement(hero, pressed_key);
				is_pressed_key_Esc_or_I = false;
			}
			system("cls");
			freeMapMemory(gameMap);

			Map_Player map_player = creatingNewMapOnCopy(oldGameMap, hero, monsters, items, inventory, is_pressed_key_Esc_or_I);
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

				std::cout << "\n0.  ( " << inventory.item[0].name << " : " << inventory.item[0].description << " : " << inventory.item[0].value << " )";
				std::cout << "\n1.  ( " << inventory.item[1].name << " : " << inventory.item[1].description << " : " << inventory.item[1].value << " )\n";

				inventory = positionItemCorrection(inventory);
				inventory.item[1] = mapItem_item.item;

				std::cout << "\n0.  ( " << inventory.item[0].name << " : " << inventory.item[0].description << " : " << inventory.item[0].value << " )";
				std::cout << "\n1.  ( " << inventory.item[1].name << " : " << inventory.item[1].description << " : " << inventory.item[1].value << " )\n";
			}
			else if (player_on == Position::Exit)
			{

			}

			freeMapMemory(oldGameMap);
			printMap(gameMap);
		}
	}
}
