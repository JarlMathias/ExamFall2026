#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameTest2DGameInstance.generated.h"

UCLASS()
class GAMETEST2D_API UGameTest2DGameInstance : public UGameInstance, public FTickableGameObject
{
	GENERATED_BODY()

public:
	
	virtual void Tick(float DeltaTime) override;

	virtual TStatId GetStatId() const override;

	virtual bool IsTickable() const override;
	
	// Stores the current sell-price multiplier for each item.
	UPROPERTY(BlueprintReadWrite, Category = "Economy")
	TMap<FName, float> SellPriceMultipliers;

	// Increase an item's sell price by a percentage.
	UFUNCTION(BlueprintCallable, Category = "Economy")
	void IncreaseSellPrice(FName ItemID, float Percentage);

	// Get the current multiplier for an item.
	UFUNCTION(BlueprintPure, Category = "Economy")
	float GetSellPriceMultiplier(FName ItemID) const;
	
	
};