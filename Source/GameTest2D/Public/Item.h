#pragma once

#include "CoreMinimal.h"
#include "Item.generated.h"

// One type of item and how many of it there are.
// Used in the ports' Items list. BlueprintType makes it usable in Blueprints (Break/Make FItem)
USTRUCT(BlueprintType)
struct GAMETEST2D_API FItem
{
    GENERATED_BODY()

public:

    // Name shown in the UI, also used to find the item in AddItem/RemoveItem, so keep it unique
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Name;

    // Text describing the item
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Description;

    // Price to buy the item
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 CostValue = 0;

    // Price you get for selling the item
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 SellValue = 0;

    // How many of the item there are (the stack size)
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Amount = 0;
};
