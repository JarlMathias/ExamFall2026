// Fill out your copyright notice in the Description page of Project Settings.

/** @file MapTiles.h
 * @brief Actor representing a single tile of the world map grid. */

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MapTiles.generated.h"

/** @brief One grid cell of the world map, rendered as a collision-less static mesh.
 *
 * Spawned and painted by AWorldGenerator, which also uses the mesh overlay material
 * to visualise boat paths. */
UCLASS()
class GAMETEST2D_API AMapTiles : public AActor
{
	GENERATED_BODY()
	
public:	
	/** @brief Creates the mesh component as root, with collision disabled. */
	AMapTiles();

protected:
	/** @brief Called when the game starts or when spawned. */
	virtual void BeginPlay() override;

public:	
	/** @brief Called every frame.
	 * @param DeltaTime Seconds since the last frame. */
	virtual void Tick(float DeltaTime) override;
	
	/** Mesh that displays the tile material and path overlay. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	/** Column-major grid index (row + column * rows) assigned by AWorldGenerator::GenerateMap(). */
	UPROPERTY(EditAnywhere, Category= "ID")
	int TileID = 0;

	/** Optional dynamic material instance for this tile (currently unused). */
	UPROPERTY()
	UMaterialInstanceDynamic* DynMaterial{ nullptr };
	
};
