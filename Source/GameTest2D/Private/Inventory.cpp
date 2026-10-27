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
			if (GetItemCount() + Amount > MaxSize)
			{
				return;
			}
			
			ExistingItem.Amount += Amount;
			return;
		}
	}

	Item.Amount = Amount;
	Items.Add(Item);
}

void Inventory::RemoveItem(FItem Item)
{
	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i].ItemData && Item.ItemData &&
			Items[i].ItemData->ItemID == Item.ItemData->ItemID)
		{
			Items.RemoveAt(i);
			return;
		}
	}
}

void Inventory::DestroyItem(FItem Item)
{
	RemoveItem(Item);
}

void Inventory::ShowAllItems()
{
	for (const FItem& Item : Items)
	{
		if (Item.ItemData)
		{
			UE_LOG(
				LogTemp,
				Warning,
				TEXT("Item: %s | Amount: %d"),
				*Item.ItemData->Name.ToString(),
				Item.Amount
			);
		}
	}
}

int32 Inventory::GetItemCount()
{
	int32 itemCount = 0;
	
	for (const FItem& Item : Items)
	{
		itemCount += Item.Amount;
	}
	
	return itemCount;
}
