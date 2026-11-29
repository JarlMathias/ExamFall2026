#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Item.h"
#include "QuickSort.h"
#include "Inventory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPortInventoryChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GAMETEST2D_API UInventory : public UActorComponent
{
	GENERATED_BODY()
	
public:
	
	UInventory();
	
	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnPortInventoryChanged OnInventoryChanged;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	int32 MaxSize = 10; 

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddItem(FItem Item, int32 Amount);
	
	// CHANGED: returns bool instead of void.
	// Returns false (and removes nothing) if the item is missing or there isn't enough of it
	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool RemoveItem(FItem Item, int32 Amount);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DestroyItem(FItem Item);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void ShowAllItems();
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 Size();
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 GetItemAmount(UItemDataAsset* Itemdata) const;
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 GetTotalAmount();
	
	// CHANGED: BlueprintCallable -> BlueprintPure, so it's a getter node without execution pins in Blueprint.
	// Also removed FORCEINLINE, a function written inside the class is already inline
	UFUNCTION(BlueprintPure, Category="Inventory")
	TArray<FItem> GetItems() const { return Items; }
	
	void Sort(FItemComparator Comparator);
	
	UFUNCTION()
	void HalfAllItems();
	UFUNCTION()
	void AllItemsRemove();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory")
	TArray<FItem> Items;
};