/** @file ItemDataAsset.h
 * @brief Data asset describing a type of item (ID, display text, prices, stack size). */
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAsset.generated.h"

/** @brief Static definition of an item type, created as a data asset in the editor (e.g. DA_Coal).
 *
 * FItem references one of these; inventories compare items by ItemID.
 */
UCLASS(BlueprintType)
class GAMETEST2D_API UItemDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	/** Unique identifier for this item; used to match items in inventories and for per-item price multipliers (e.g. "Driftwood", "Tuna", "Pearl"). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FName ItemID;

	/** Name displayed to the player. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Name;

	/** Description displayed to the player. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Description;

	/** The normal/default price when selling this item (before any port multiplier). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Economy")
	int32 BaseSellValue = 0;

	/** The normal/default price when buying this item (before any port multiplier). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Economy")
	int32 CostValue = 0;

	/** Maximum amount intended for one inventory slot. Note: currently not enforced by UInventory::AddItem. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 MaxStackSize = 99;
};