#pragma once

#include "CoreMinimal.h"
#include "Item.h"

class GAMETEST2D_API Inventory
{
public:
	TArray<FItem> Items;
	int32 MaxSize = 20; 

	void AddItem(FItem Item, int32 Amount);
	void RemoveItem(FItem Item);
	void DestroyItem(FItem Item);
	void ShowAllItems();
	int32 GetItemCount();
};