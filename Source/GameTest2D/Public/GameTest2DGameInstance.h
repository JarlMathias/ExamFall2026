#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameTest2DGameInstance.generated.h"

UCLASS()
class GAMETEST2D_API UGameTest2DGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USkillTree> SkillTree;

	// Stores the current sell-price multiplier for each item.
	UPROPERTY(BlueprintReadWrite, Category = "Economy")
	TMap<FName, float> SellPriceMultipliers;

	// Increase an item's sell price by a percentage.
	UFUNCTION(BlueprintCallable, Category = "Economy")
	void IncreaseSellPrice(FName ItemID, float Percentage);

	// Get the current multiplier for an item.
	UFUNCTION(BlueprintPure, Category = "Economy")
	float GetSellPriceMultiplier(FName ItemID) const;
	
	float GlobalBoatSpeed = 1.0f;
};