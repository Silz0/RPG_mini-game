#include "Inventory.h"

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