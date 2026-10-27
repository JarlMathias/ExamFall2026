#include "Inventory.h"

void UInventory::AddItem(FItem Item, int32 Amount)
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
			if (Items.Num() + Amount > MaxSize)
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

void UInventory::RemoveItem(FItem Item, int32 Amount)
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
			if (ExistingItem.Amount - Amount <= 0)
			{
				DestroyItem(ExistingItem);
				return;
			}
			
			ExistingItem.Amount -= Amount;
			return;
		}
	}
}

void UInventory::DestroyItem(FItem Item)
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

void UInventory::ShowAllItems()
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