// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <vector>
#include "CoreMinimal.h"
#include "TimerManager.h"
#include "GameFramework/Actor.h"
#include "MapTiles.h"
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
	
	void ChangeMap();
	
	UFUNCTION()
	void RemoveOverlay();
	
	// Tiles 
	UPROPERTY(EditDefaultsOnly, Category = "Tiles")
	TSubclassOf<AMapTiles> TileClass;
	
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileOne;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileTwo;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileThree;
	
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* StormTile;
	
	// Materials for the land
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* LandCenterTile;
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* LandCornerTile;
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* LandSideTile;
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* LandOppositeSidesTile;
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* LandThreeSidesTile;
	
	// for the path visualisation overlay
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayMaterial;
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayStraightUpDown;
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayStraightSide;
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayTopRightCorner;
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayBottomLeftCorner;
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayBottomRightCorner;
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayTopLeftCorner;
	
	UPROPERTY()
	TArray<AMapTiles*> SpawnedTiles;
	
	void PrintGrid(const std::vector<std::vector<int>>& Grid);
	
	UFUNCTION()
	void EventFunction();
	
	void PathVisulization(int boatX, int boatY, int goalX, int goalY);
	
	bool bIsEventActive = false;
	
	float eventTime = 5.f;
};
