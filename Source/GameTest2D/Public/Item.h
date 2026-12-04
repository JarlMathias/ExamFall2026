/** @file Item.h
 * @brief Defines FItem, a single inventory slot (item definition + amount). */
#pragma once

#include "CoreMinimal.h"
#include "ItemDataAsset.h"
#include "Item.generated.h"

/** @brief One inventory slot: which item it is and how many of it.
 *
 * Stored in UInventory::Items. Two FItems refer to the same item when their
 * ItemData->ItemID values match.
 */
USTRUCT(BlueprintType)
struct GAMETEST2D_API FItem
{
    GENERATED_BODY()

public:

    /** The definition (data asset) of this item, for example DA_Coal. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
    TObjectPtr<UItemDataAsset> ItemData = nullptr;

    /** How many of this item are in the inventory slot. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 Amount = 1;
};