/** @file Inventory.h
 * @brief Actor component that stores stacks of items (FItem) for ports and boats. */
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Item.h"
#include "QuickSort.h"
#include "Inventory.generated.h"

/** @brief Broadcast whenever the contents of a UInventory change (item added, removed or destroyed). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPortInventoryChanged);

/** @brief Inventory component holding a list of item stacks.
 *
 * Each entry in Items is one slot: an item definition plus an amount. Items are matched by
 * UItemDataAsset::ItemID, so adding an item that already exists stacks onto the existing slot.
 * MaxSize limits the number of slots, not the total amount of items.
 * Used by both ports (AC_PortBase) and boats (Aboat_blueprint).
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GAMETEST2D_API UInventory : public UActorComponent
{
	GENERATED_BODY()
	
public:
	
	/** @brief Sets default values. The component never ticks. */
	UInventory();
	
	/** Fired after any change to the inventory contents; UI widgets (e.g. WBP_Port) bind to this to refresh. */
	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnPortInventoryChanged OnInventoryChanged;
	
	/** Maximum number of slots (distinct items). Stacking onto an existing slot is not limited by this. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	int32 MaxSize = 10; 

	/** @brief Adds an amount of an item to the inventory.
	 *
	 * If a slot with the same ItemID exists, the amount is stacked onto it. Otherwise a new slot is
	 * created, unless the inventory already has MaxSize slots. Does nothing if Item has no ItemData
	 * or Amount <= 0. Broadcasts OnInventoryChanged on success.
	 * @note UItemDataAsset::MaxStackSize is not enforced here.
	 * @param Item The item to add; only its ItemData is used (its Amount is overwritten).
	 * @param Amount How many to add.
	 */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddItem(FItem Item, int32 Amount);
	
	/** @brief Removes an amount of an item from its slot.
	 *
	 * Changed from returning void to returning bool. If the slot reaches zero it is removed
	 * completely (via DestroyItem). Broadcasts OnInventoryChanged on success.
	 * @param Item The item to remove (matched by ItemID).
	 * @param Amount How many to remove.
	 * @return true if the items were removed; false (and nothing is removed) if the item is missing,
	 *         there isn't enough of it, Item has no ItemData, or Amount <= 0.
	 */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool RemoveItem(FItem Item, int32 Amount);
	
	/** @brief Removes the whole slot matching the item's ItemID, regardless of amount.
	 *
	 * Broadcasts OnInventoryChanged if a slot was removed.
	 * @param Item The item whose slot should be removed.
	 */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DestroyItem(FItem Item);
	
	/** @brief Debug helper: logs the name and amount of every item to LogTemp. */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void ShowAllItems();
	
	/** @brief Gets the number of used slots.
	 * @return Number of slots (distinct items), not the total item amount.
	 */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 Size();
	
	/** @brief Gets how many of a given item the inventory holds (matched by ItemID).
	 * @param Itemdata The item definition to look for.
	 * @return The amount in the matching slot, or 0 if not found or Itemdata is null.
	 */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 GetItemAmount(UItemDataAsset* Itemdata) const;
	
	/** @brief Gets the sum of the amounts of all slots.
	 * @return Total number of individual items in the inventory.
	 */
	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 GetTotalAmount();
	
	/** @brief Gets a copy of all item slots.
	 *
	 * BlueprintPure (instead of BlueprintCallable) so it is a getter node without execution pins.
	 * FORCEINLINE was removed since a function defined inside the class is already inline.
	 * @return Copy of the Items array.
	 */
	UFUNCTION(BlueprintPure, Category="Inventory")
	TArray<FItem> GetItems() const { return Items; }
	
	/** @brief Sorts the item slots in place using quicksort.
	 * @param Comparator Function returning true if the first item should come before the second.
	 */
	void Sort(FItemComparator Comparator);
	
	/** @brief Removes half (rounded down) of every item stack, then broadcasts OnInventoryChanged. */
	UFUNCTION()
	void HalfAllItems();
	/** @brief Removes every item from the inventory, then broadcasts OnInventoryChanged. */
	UFUNCTION()
	void AllItemsRemove();

protected:
	/** The item slots. Each entry is one distinct item with its amount. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory")
	TArray<FItem> Items;
};