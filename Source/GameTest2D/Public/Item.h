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
    int32 CostValue = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 SellValue = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Amount = 0;
};
