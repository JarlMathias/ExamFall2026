#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "Inventory.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GAMETEST2D_API UInventory : public UActorComponent
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	int32 MaxSize = 20; 

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddItem(FItem Item, int32 Amount);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void RemoveItem(FItem Item, int32 Amount);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DestroyItem(FItem Item);
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void ShowAllItems();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory")
	TArray<FItem> Items;
};