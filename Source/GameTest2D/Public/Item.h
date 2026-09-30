#pragma once

#include "CoreMinimal.h"
#include "ItemDataAsset.h"
#include "Item.generated.h"

USTRUCT(BlueprintType)
struct GAMETEST2D_API FItem
{
    GENERATED_BODY()

public:

    // The definition of this item.
    // For example: DA_Coal
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
    TObjectPtr<UItemDataAsset> ItemData = nullptr;

    // How many of this item are in the inventory slot.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 Amount = 1;
};