#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Inventory.h"
#include "boat_blueprint.h"
#include "Kismet/GameplayStatics.h"
#include "Maps.h"
#include "boat_blueprint.h"
#include "PirateShip.h"
#include "vector"
#include "GameTest2DGameInstance.generated.h"

class Aboat_blueprint;
class USkillTree;

UCLASS()
class GAMETEST2D_API UGameTest2DGameInstance : public UGameInstance
{	
	GENERATED_BODY()

public:
	virtual void Init() override;
	
	// Global gold
	UPROPERTY(BlueprintReadWrite)
	int32 Gold;
	
	//Skilltree
	UPROPERTY(BlueprintReadOnly, Category = "SkillTree")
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
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void ResetGameData();
	
	
	// Current map
	std::vector<std::vector<int>> Map;
	std::vector<std::vector<int>> NotStormMap;
	

	
	
	
	float GlobalBoatSpeed = 1.0f;
	
	int32 GlobalBoatCapacity = 10;
	
	UFUNCTION()
	void changeMap(FString mapName, FString notStormMapName);
	
	UFUNCTION(BlueprintCallable)
	void GoldUpdate();
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<APirateShip> PirateShipClass;
	
	int PiratesSpawned = 1;
	
	UFUNCTION(BlueprintCallable)
	void SpawnBoat();
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<Aboat_blueprint> BoatClass;

	void UpdateBoatSpeed();
	
	void UpdateBoatCapacity();
	
	UPROPERTY(BlueprintReadWrite)
	TArray<Aboat_blueprint*> Boats;
	
	UPROPERTY(BlueprintReadWrite)
	float CostPerBoat = 200;
	
	void RefreshWidgets();
};

