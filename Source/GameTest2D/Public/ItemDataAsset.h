#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAsset.generated.h"

UCLASS(BlueprintType)
class GAMETEST2D_API UItemDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	// Unique identifier for this item.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FName ItemID;

	// Name displayed to the player.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Name;

	// Description displayed to the player.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Description;

	// The normal/default price when selling this item.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Economy")
	int32 BaseSellValue = 0;

	// The normal/default price when buying this item.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Economy")
	int32 CostValue = 0;

	// Maximum amount that can be stored in one inventory slot.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 MaxStackSize = 99;
};