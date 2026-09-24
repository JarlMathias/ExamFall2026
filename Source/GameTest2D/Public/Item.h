#pragma once

#include "CoreMinimal.h"
#include "Item.generated.h"

USTRUCT(BlueprintType)
struct GAMETEST2D_API FItem
{
    GENERATED_BODY()

public:

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 CostValue;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 SellValue;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Amount;
};