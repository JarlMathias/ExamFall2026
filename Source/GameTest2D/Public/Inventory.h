#pragma once

#include "CoreMinimal.h"
#include "Item.h"

class GAMETEST2D_API Inventory
{
public:
	TArray<FItem> Items;

	void AddItem(FItem Item, int32 Amount);
	void RemoveItem(FItem Item);
	void CreateItem(FItem Item);
	void DestroyItem(FItem Item);
	void ShowAllItems();
};