/** @file Inventory.cpp
 * @brief Implementation of UInventory: adding, removing, counting and sorting item stacks. */
#include "Inventory.h"

#include "IDetailTreeNode.h"

/** @brief Disables ticking; the inventory is purely event driven. */
UInventory::UInventory()
{
	PrimaryComponentTick.bCanEverTick = false;
}

/** @brief Stacks onto an existing slot with the same ItemID, or adds a new slot if there is room. */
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
			// CHANGED: removed the old "Items.Num() + Amount > MaxSize" check from here.
			// It compared the number of slots with the item amount, so stacking 25 coal failed with MaxSize 20.
			// Stacking onto an existing slot doesn't use a new slot, so no MaxSize check here
			ExistingItem.Amount += Amount;
			// ADDED: tell anything listening (like WBP_Port) that the inventory changed
			OnInventoryChanged.Broadcast();
			return;
		}
	}

	// ADDED: the MaxSize check now lives here instead.
	// New item needs a new slot, so stop if the inventory is full
	if (Items.Num() >= MaxSize)
	{
		return;
	}

	Item.Amount = Amount;
	Items.Add(Item);
	// ADDED: tell anything listening (like WBP_Port) that the inventory changed
	OnInventoryChanged.Broadcast();
}

/** @brief Removes Amount of the item; deletes the slot if it reaches zero.
 * Changed from void to bool: true = the items were removed, false = nothing was removed
 * (item missing, not enough of it, or bad input). */
bool UInventory::RemoveItem(FItem Item, int32 Amount)
{
	if (!Item.ItemData || Amount <= 0)
	{
		return false;
	}

	for (FItem& ExistingItem : Items)
	{
		if (ExistingItem.ItemData &&
			ExistingItem.ItemData->ItemID == Item.ItemData->ItemID)
		{
			// ADDED: before, removing 10 from a stack of 3 deleted the whole stack.
			// Now it refuses and removes nothing, like the old port version did
			if (ExistingItem.Amount < Amount)
			{
				return false;
			}

			ExistingItem.Amount -= Amount;
			if (ExistingItem.Amount <= 0)
			{
				// None left, remove the slot completely (DestroyItem broadcasts the change)
				DestroyItem(ExistingItem);
			}
			else
			{
				// ADDED: tell anything listening (like WBP_Port) that the inventory changed
				OnInventoryChanged.Broadcast();
			}
			return true;
		}
	}

	// Item wasn't found in the inventory
	return false;
}

/** @brief Removes the first slot whose ItemID matches, regardless of amount. */
void UInventory::DestroyItem(FItem Item)
{
	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i].ItemData && Item.ItemData &&
			Items[i].ItemData->ItemID == Item.ItemData->ItemID)
		{
			Items.RemoveAt(i);
			// ADDED: tell anything listening (like WBP_Port) that the inventory changed
			OnInventoryChanged.Broadcast();
			return;
		}
	}
}

/** @brief Returns the amount of the slot matching Itemdata's ItemID, or 0 if none.
 * Added because the function was declared in Inventory.h but had no body (linker error).
 * Works like the old AC_PortBase::GetItemAmount, but matches by ItemID instead of name. */
int32 UInventory::GetItemAmount(UItemDataAsset* Itemdata) const
{
	// No item given, so there is nothing to count
	if (!Itemdata)
	{
		return 0;
	}

	// FindByPredicate returns a pointer to the first item with the same ItemID, or nullptr if there is none
	const FItem* Found = Items.FindByPredicate([&](const FItem& I)
	{
		return I.ItemData && I.ItemData->ItemID == Itemdata->ItemID;
	});
	// Return its amount if found and 0 if not
	return Found ? Found->Amount : 0;
}

/** @brief Sums the amounts of all slots. */
int32 UInventory::GetTotalAmount()
{
	int32 TotalAmount = 0;
	
	for (FItem& item : Items)
	{
		TotalAmount += GetItemAmount(item.ItemData);
	}
	
	return TotalAmount;
}

/** @brief Sorts Items in place with QuickSortArray (see QuickSort.h). */
void UInventory::Sort(FItemComparator Comparator)
{
	QuickSortArray(Items, 0, Items.Num() - 1, Comparator);
}

/** @brief Removes half (rounded down) of every stack. */
void UInventory::HalfAllItems()
{
	for (FItem& Item : Items)
	{
     	if (Item.ItemData)
     	{
     		RemoveItem(Item, Item.Amount / 2);
     	}
    }
	
	OnInventoryChanged.Broadcast();
}

/** @brief Removes every item stack from the inventory. */
void UInventory::AllItemsRemove()
{
	// NOTE: RemoveItem -> DestroyItem calls Items.RemoveAt while this ranged-for is iterating Items,
	// which skips elements and triggers UE's "array changed during ranged-for" check
	for (int i = Items.Num() - 1; i >= 0; i--)
	{
		RemoveItem(Items[i], Items[i].Amount);
	}
	
	OnInventoryChanged.Broadcast();
}
/** @brief Debug helper: logs every item name and amount to LogTemp. */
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

/** @brief Returns the number of used slots. */
int32 UInventory::Size()
{
	return Items.Num();
}