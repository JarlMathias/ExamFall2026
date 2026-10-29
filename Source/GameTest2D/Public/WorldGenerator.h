// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <vector>
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MapTiles.h"
#include "TimerManager.h"
#include "WorldGenerator.generated.h"

UCLASS()
class GAMETEST2D_API AWorldGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWorldGenerator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	FTimerHandle delay;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void GenerateMap(const std::vector<std::vector<int>>& grid);
	
	void ChangeMap(const std::vector<std::vector<int>>& inGrid);
	
	// Tiles 
	UPROPERTY(EditDefaultsOnly, Category = "Tiles")
	TSubclassOf<AMapTiles> TileClass;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileNegative;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileOne;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileTwo;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileThree;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* OverlayMaterial;
	
	UPROPERTY()
	TArray<AMapTiles*> SpawnedTiles;
	
	void PrintGrid(const std::vector<std::vector<int>>& Grid);
	
	void DelayedFunction();
	
	void PathVisulization(const std::vector<std::pair<int, int>>& path);
	
};
