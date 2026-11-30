#pragma once
#include "Item.h"
#include "Restock.generated.h"

class AC_PortBase;
class UInventory;
struct FItem;

UCLASS()
class GAMETEST2D_API ARestock : public APawn
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	
	TArray<TWeakObjectPtr<AC_PortBase>> Ports;
	
	TArray<TArray<FItem>> OriginalInventories;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Restock")
	float RestockInterval = 50.0f;
	
	FTimerHandle InventoryTimerHandle;

	void UpdateInventories();
};
