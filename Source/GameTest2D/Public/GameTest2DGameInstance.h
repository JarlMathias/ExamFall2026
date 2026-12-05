/** @file GameTest2DGameInstance.h
 * @brief Persistent game instance holding global game state (gold, skill tree, economy, maps, boats). */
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

/** @brief Game instance that persists across levels and stores global game state.
 * Owns the player's gold, the skill tree, item sell-price multipliers, the current
 * map grids and global boat stats, and handles spawning of boats and pirate ships. */
UCLASS()
class GAMETEST2D_API UGameTest2DGameInstance : public UGameInstance
{	
	GENERATED_BODY()

public:
	/** @brief Loads the default map, creates and builds the skill tree, and sets starting gold. */
	virtual void Init() override;
	
	/** Global amount of gold owned by the player. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Economy")
	int32 Gold = 100;
	
	/** Skill tree instance owned by the game instance; created in Init(). */
	UPROPERTY(BlueprintReadOnly, Category = "SkillTree")
	TObjectPtr<USkillTree> SkillTree;
	
	/** Current sell-price multiplier for each item, keyed by item ID. Missing entries mean 1.0. */
	UPROPERTY(BlueprintReadWrite, Category = "Economy")
	TMap<FName, float> SellPriceMultipliers;

	/** @brief Increases an item's sell price by a percentage (compounds on the current multiplier).
	 * @param ItemID ID of the item to modify.
	 * @param Percentage Percentage to increase by (e.g. 10 = +10%). */
	UFUNCTION(BlueprintCallable, Category = "Economy")
	void IncreaseSellPrice(FName ItemID, float Percentage);

	/** @brief Gets the current sell-price multiplier for an item.
	 * @param ItemID ID of the item.
	 * @return The multiplier, or 1.0 if the item has never been modified. */
	UFUNCTION(BlueprintPure, Category = "Economy")
	float GetSellPriceMultiplier(FName ItemID) const;
	
	/** @brief Resets gold, global boat speed/capacity and the skill tree to their starting values. */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void ResetGameData();
	
	
	/** Current map grid loaded from CSV (used for pathfinding; may contain storm tiles). */
	std::vector<std::vector<int>> Map;
	/** Map grid for the same level without storms. */
	std::vector<std::vector<int>> NotStormMap;
	
	/** Speed applied to all boats; modified by skills. */
	float GlobalBoatSpeed = 0.80f;
	
	/** Inventory capacity applied to all boats; modified by skills. */
	int32 GlobalBoatCapacity = 10;
	
	/** @brief Loads new map grids from CSV files.
	 * @param mapName Path of the CSV file for Map.
	 * @param notStormMapName Path of the CSV file for NotStormMap. */
	UFUNCTION()
	void changeMap(FString mapName, FString notStormMapName);
	
	/** @brief Spawns a pirate ship when gold exceeds 1000 times PiratesSpawned. */
	UFUNCTION(BlueprintCallable)
	void GoldUpdate();
	
	/** Pirate ship class spawned by GoldUpdate(). */
	UPROPERTY(EditAnywhere)
	TSubclassOf<APirateShip> PirateShipClass;
	
	/** Pirate spawn counter that scales the gold threshold in GoldUpdate(); starts at 1. */
	int PiratesSpawned = 1;
	
	/** @brief Spawns a new boat at the origin, adds it to Boats and applies GlobalBoatSpeed. */
	UFUNCTION(BlueprintCallable)
	void SpawnBoat();
	
	/** Boat class spawned by SpawnBoat(). */
	UPROPERTY(EditAnywhere)
	TSubclassOf<Aboat_blueprint> BoatClass;

	/** @brief Applies GlobalBoatSpeed to every boat in the world. */
	void UpdateBoatSpeed();
	
	/** @brief Applies GlobalBoatCapacity as the inventory max size of every boat in the world. */
	void UpdateBoatCapacity();
	
	/** Boats spawned through SpawnBoat(). */
	UPROPERTY(BlueprintReadWrite)
	TArray<Aboat_blueprint*> Boats;
	
	/** Gold cost of buying a new boat. */
	UPROPERTY(BlueprintReadWrite)
	float CostPerBoat = 200;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<AC_PortBase*> Ports;
	
	/** @brief Refreshes the currently open boat widget and port (inventory/resource) widget, if any. */
	void RefreshWidgets();
	
	//Materials to Distigiush the boats from eachother
	UPROPERTY(EditAnywhere)
	UMaterialInterface* BoatMaterial1;
	UPROPERTY(EditAnywhere)
	UMaterialInterface* BoatMaterial2;
	UPROPERTY(EditAnywhere)
	UMaterialInterface* BoatMaterial3;
	UPROPERTY(EditAnywhere)
	UMaterialInterface* BoatMaterial4;
	
	UFUNCTION(BlueprintPure, Category = "UI")
	static UUserWidget* GetCurrentlyOpenWidget();
	
	UFUNCTION(BlueprintCallable)
	void GetLocations();
};

