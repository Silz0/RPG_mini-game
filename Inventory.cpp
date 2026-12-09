#include "Inventory.h"
#include "Player.h"
#include "Menu.h"

#include <iostream>
#include <conio.h>

MapItems creatingNewItems(const int& what_level_now)
{
	MapItems newItems;

	newItems.item[0].onMap = true;

	switch (what_level_now)
	{
	case 1:
		newItems.item[0].x = 4;
		newItems.item[0].y = 4;
		break;

	case 2:
		newItems.item[0].x = 4;
		newItems.item[0].y = 5;
		break;

	case 3:
		newItems.item[0].x = 8;
		newItems.item[0].y = 5;

		newItems.item[1].x = 7;
		newItems.item[1].y = 9;
		newItems.item[1].onMap = true;
		break;
	}

	return newItems;
}

MapItem_Item addingItemToInventory(const MapItem& item, const int& what_level_now)
{
	MapItem itemOnMap = item;
	Item NewItem;

	switch (what_level_now)
	{
	case 1:
		NewItem = ITEMS_TEMPLATES.at(1);
		break;

	case 2:
		NewItem = ITEMS_TEMPLATES.at(1);
		break;

	case 3:
		if (itemOnMap.x == 8 and itemOnMap.y == 5)
		{
			NewItem = ITEMS_TEMPLATES.at(2);
		}
		else if (itemOnMap.x == 7 and itemOnMap.y == 9)
		{
			NewItem = ITEMS_TEMPLATES.at(3);
		}
		break;
	}
	itemOnMap.onMap = false;

	return { itemOnMap, NewItem };
}

Inventory positionItemCorrection(const Inventory& inventory)
{
	Inventory newInventory;
	if (inventory.item[0].name == "" and inventory.item[1].name != "")
	{
		newInventory.item[0] = inventory.item[1];
	}
	else
	{
		newInventory = inventory;
	}
	return newInventory;
}

Inventory_Player_and_usedItem inventoryInterface(const Inventory& inventory, const Player& player, std::string& errors)
{
	Inventory usedIventory = inventory;
	Player newPlayer = player;
	Item usedItem = {};
	int inem_index;

	system("cls");

	if (usedIventory.item[0].name == "" and usedIventory.item[1].name == "")
	{
		errors = "\nИнвентарь пуст!\n";
		return { usedIventory, newPlayer, usedItem };
	}

	std::cout << "========================= Инвентарь =========================\n\n";
	std::cout << "1. " << inventory.item[0].name << "\r\033[35C" << "2. " << inventory.item[1].name << '\n';
	std::cout << inventory.item[0].description << "\r\033[35C" << inventory.item[1].description << '\n';
	std::cout << "\n+" << inventory.item[0].value << ' ' << inventory.item[0].valueType << "\r\033[35C+" << inventory.item[1].value << ' ' << inventory.item[1].valueType << '\n';

	std::cout << "\nВыход (Esc)";
	std::cout << "\nИспользовать предмет: ";

	int action = _getch();

	while (true)
	{
		if (action == 209 or action == 208)
		{
			int action_RU = _getch();
			action = (action << 8) | action_RU;
		}

		if (action == Esc or action == 'i' or action == 'I' or action == 0xD188 or action == 0xD0A8)
		{
			return { usedIventory, newPlayer, usedItem };
		}
		else if (action == key_1)
		{
			inem_index = 0;
			break;
		}
		else if (action == key_2)
		{
			inem_index = 1;
			break;
		}
		else
		{
			action = _getch();
		}
	}
	if (usedIventory.item[inem_index].name == "")
	{
		errors = "\nCлот инвентаря пуст!\n";
	}
	else
	{
		if (usedIventory.item[inem_index].valueType == "Хп")
		{
			if (newPlayer.health == newPlayer.maxHealth)
			{
				errors = "\nУ вас полное здоровье!\n";
				return { usedIventory, newPlayer, usedItem };
			}
			else if ((newPlayer.health + usedIventory.item[inem_index].value) > newPlayer.maxHealth)
			{
				newPlayer.health = newPlayer.maxHealth;
			}
			else
			{
				newPlayer.health += usedIventory.item[inem_index].value;
			}
		}
		else if (usedIventory.item[inem_index].valueType == "Урон")
		{
			newPlayer.attack += usedIventory.item[inem_index].value;
		}
	}

	usedItem = usedIventory.item[inem_index];
	usedIventory.item[inem_index] = {};
	return { usedIventory, newPlayer, usedItem };
}