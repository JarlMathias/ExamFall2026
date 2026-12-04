// Fill out your copyright notice in the Description page of Project Settings.

/** @file WorldGenerator.h
 * @brief Actor that spawns the tile grid, paints it from the current map and drives storm events and path previews. */

#pragma once

#include <vector>
#include "CoreMinimal.h"
#include "boat_blueprint.h"
#include "TimerManager.h"
#include "GameFramework/Actor.h"
#include "MapTiles.h"
#include "StormVisualization.h"
#include "WorldGenerator.generated.h"


/** @brief Builds and manages the visual tile map of the world.
 *
 * Spawns one AMapTiles actor per grid cell, assigns water/land materials based on the
 * game instance's current map, toggles storm visualisation actors, periodically swaps
 * between the default map and a storm map, and draws path overlays for boat travel. */
UCLASS()
class GAMETEST2D_API AWorldGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	/** @brief Sets default values for this actor's properties (enables ticking). */
	AWorldGenerator();

protected:
	/** @brief Spawns the tile grid from the game instance's map, caches storm actors and starts the storm event timer. */
	virtual void BeginPlay() override;
	
	/** Timer handle used to schedule the next EventFunction() call. */
	FTimerHandle delay;

public:	
	/** @brief Called every frame.
	 * @param DeltaTime Seconds since the last frame. */
	virtual void Tick(float DeltaTime) override;
	
	/** @brief Spawns one tile actor per grid cell (100 units apart) and then paints them via ChangeMap().
	 * @param grid Map grid used to determine the number of rows and columns. */
	void GenerateMap(const std::vector<std::vector<int>>& grid);
	
	/** @brief Re-applies materials to all spawned tiles from the game instance's current map.
	 *
	 * Land tiles (-1) get coastline-aware materials rotated by neighbour layout, water tiles
	 * (1-3) get their cost material, and storm tiles (6) reveal the matching storm actor.
	 * All storm actors are hidden first. */
	void ChangeMap();
	
	/** @brief Removes the preview path overlays (normal and storm) from the map. */
	UFUNCTION()
	void RemoveOverlayOnMap();
	
	/** Tile actor class spawned for each grid cell. */
	UPROPERTY(EditDefaultsOnly, Category = "Tiles")
	TSubclassOf<AMapTiles> TileClass;
	
	/** Material for water tiles with cost 1. */
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileOne;
	
	/** Material for water tiles with cost 2. */
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileTwo;
	
	/** Material for water tiles with cost 3. */
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* TileThree;
	
	/** Material intended for storm tiles (currently not applied in ChangeMap()). */
	UPROPERTY(EditAnywhere, Category="Apperance")
	UMaterial* StormTile;
	
	/** Land material for a tile surrounded by land on all four sides (no coastline). */
	UPROPERTY(EditAnywhere, Category="GroundTiles")
	UMaterial* LandCenterTile;
	/** Land material for a tile with ocean on all four sides. */
	UPROPERTY(EditAnywhere, Category="GroundTiles")
	UMaterial* AllCoastlineTile;
	/** Land material for a corner tile (ocean on two adjacent sides); rotated per corner. */
	UPROPERTY(EditAnywhere, Category="GroundTiles")
	UMaterial* LandCornerTile;
	/** Land material for a tile with ocean on one side; rotated per side. */
	UPROPERTY(EditAnywhere, Category="GroundTiles")
	UMaterial* LandSideTile;
	/** Land material for a tile with ocean on two opposite sides; rotated per axis. */
	UPROPERTY(EditAnywhere, Category="GroundTiles")
	UMaterial* LandOppositeSidesTile;
	/** Land material for a tile with ocean on three sides; rotated per open side. */
	UPROPERTY(EditAnywhere, Category="GroundTiles")
	UMaterial* LandThreeSidesTile;
	
	/** Most recently created dynamic material instance, used to set the "RotationAngle" parameter on land tiles. */
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;
	/** Rotation angle value for land materials (currently unused; ChangeMap() uses hard-coded angles). */
	UPROPERTY(EditAnywhere, Category = "Material")
	float RotationAngle = 0.25f;
	
	/** Generic path overlay material (currently unused by GetOverlayFor()). */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayMaterial;
	/** Path overlay for a straight segment along the X axis (grid rows). */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayStraightUpDown;
	/** Path overlay for a straight segment along the Y axis (grid columns). */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayStraightSide;
	/** Path overlay for a top-right corner turn. */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayTopRightCorner;
	/** Path overlay for a bottom-left corner turn. */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayBottomLeftCorner;
	/** Path overlay for a bottom-right corner turn. */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayBottomRightCorner;
	/** Path overlay for a top-left corner turn. */
	UPROPERTY(EditAnywhere, Category="Overlay Paths")
	UMaterialInterface* OverlayTopLeftCorner;
	
	/** All tile actors spawned by GenerateMap(), in row-major order (row outer, column inner). */
	UPROPERTY()
	TArray<AMapTiles*> SpawnedTiles;
	
	/** Tiles currently showing the preview overlay for the normal (shortest) path. */
	UPROPERTY()
	TArray<AMapTiles*> PathVisualsForNormalTravel;
	
	/** Tiles currently showing the preview overlay for the storm-avoiding path. */
	UPROPERTY()
	TArray<AMapTiles*> PathVisualsForStormTravel;
	
	/** All AStormVisualization actors in the level, cached in BeginPlay(). */
	UPROPERTY()
	TArray<AActor*> StormActorsArray;
	
	/** @brief Prints a grid for debugging (declared only; no definition exists).
	 * @param Grid Grid to print. */
	void PrintGrid(const std::vector<std::vector<int>>& Grid);
	
	/** @brief Timer callback that toggles the storm event.
	 *
	 * If a storm is active it reverts to the default map; otherwise it picks one of three
	 * storm maps at random. Updates the game instance maps, repaints via ChangeMap() and
	 * re-arms the timer with the next event duration. */
	UFUNCTION()
	void EventFunction();
	
	/** @brief Shows a path preview overlay from a boat to a goal (used while a port widget is open).
	 *
	 * Draws the normal A* path and, if a storm is active, also the storm-avoiding path.
	 * @param boatX Boat world X position.
	 * @param boatY Boat world Y position.
	 * @param goalX Goal world X position.
	 * @param goalY Goal world Y position. */
	void PathVisulization(int boatX, int boatY, int goalX, int goalY);
	
	/** @brief Removes the overlay material from the given tiles and empties the array.
	 * @param Tiles Tiles to clear; reset on return. */
	void ClearTiles(TArray<AMapTiles*>& Tiles);
	
	/** @brief Paints path overlays on the tiles along a path, skipping its first and last cell.
	 * @param Path Grid path as (x, y) pairs.
	 * @param StartIndex Index into Path after which drawing begins.
	 * @param OutTiles Receives every tile that was painted. */
	void DrawPath(const std::vector<std::pair<int, int>>& Path, int StartIndex, TArray<AMapTiles*>& OutTiles);
	
	/** @brief Chooses the overlay material for a path cell based on its previous and next cells.
	 * @param prevX Previous cell X.
	 * @param prevY Previous cell Y.
	 * @param x Current cell X.
	 * @param y Current cell Y.
	 * @param nextX Next cell X.
	 * @param nextY Next cell Y.
	 * @return Straight or corner overlay material, or nullptr if no pattern matches. */
	UMaterialInterface* GetOverlayFor(int prevX, int prevY, int x, int y, int nextX, int nextY) const;
	
	/** True while a storm map is active. */
	bool bIsEventActive = false;
	
	/** Delay in seconds until the next EventFunction() call. */
	float eventTime = 5.f;
	
	/** @brief Commits the previewed path (normal or storm) to a boat and discards the other preview.
	 * @param boat Boat that receives the path overlay tiles; ignored if null.
	 * @param bIsStorm True to use the storm-avoiding path, false for the normal path. */
	void SetBoatPathFinding(Aboat_blueprint* boat, bool bIsStorm);
	
	/** @brief Removes the overlay material from every spawned tile (tracking arrays are left untouched). */
	void ClearAllTiles();
};
