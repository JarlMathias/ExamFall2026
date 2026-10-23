#include "Inventory.h"

void Inventory::AddItem(FItem Item, int32 Amount)
{
	if (!Item.ItemData || Amount <= 0)
	{
		return;
	}

	for (FItem& ExistingItem : Items)
	{
		if (ExistingItem.ItemData &&
			ExistingItem.ItemData->ItemID == Item.ItemData->ItemID)
		{
			ExistingItem.Amount += Amount;
			return;
		}
	}

	Item.Amount = Amount;
	Items.Add(Item);
}