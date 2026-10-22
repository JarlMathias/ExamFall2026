#pragma once
#include "Item.h"


class Inventory
{
public:
	TArray<FItem> InventoryList;
	
	UFUNCTION(BlueprintCallable)
	void AddItem(FItem& Item, int Amount);
	void RemoveItem(FItem& Item);
	void CreateItem(FItem& Item);
	void DestroyItem(FItem& Item);
	
};
