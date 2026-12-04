// Fill out your copyright notice in the Description page of Project Settings.

/** @file WorldGenerator.cpp
 * @brief Implementation of AWorldGenerator: tile spawning, map painting, storm events and path overlays. */


#include "WorldGenerator.h"
#include "boat_blueprint.h"
#include "Maps.h"
#include "Engine/Engine.h"
#include "Misc/Paths.h"
#include "GameTest2DGameInstance.h"

/** @brief Enables ticking for this actor. */
AWorldGenerator::AWorldGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
}

/** @brief Builds the map, starts the first storm event timer and caches storm actors. */
void AWorldGenerator::BeginPlay()
{
	Super::BeginPlay();
	
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;

	GenerateMap(Grid);
	
	bIsEventActive = false;
	
	eventTime = FMath::RandRange(1, 2);
	 
	GetWorldTimerManager().SetTimer(
		delay,
		this,
		&AWorldGenerator::EventFunction,
		eventTime,
		false
	);
	
	// Note: cached after GenerateMap(), so the initial ChangeMap() call sees no storm actors
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AStormVisualization::StaticClass(), StormActorsArray);
	
}

/** @brief Per-frame update (no custom logic). */
void AWorldGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

/** @brief Toggles between the default map and a random storm map, then re-arms the timer. */
void AWorldGenerator::EventFunction()
{
	
	FString mapName = "maps/DefaultMap.csv";
	FString notStormMapName = "maps/DefaultMap.csv";
	
	// Storm active: revert to the default map and wait 100-200 s before the next storm
	if (bIsEventActive)
	{
		mapName = "maps/DefaultMap.csv"; 
		notStormMapName = "maps/DefaultMap.csv";
		bIsEventActive = false;
		eventTime = FMath::RandRange(100, 200);
	}
	else
	{
		// No storm: pick one of three storm maps (traversable + storm-avoiding variant), lasting 100 s
		int random = FMath::RandRange(1, 3);
		
		if (random == 1) {mapName = "maps/StormOneAble.csv"; notStormMapName = "maps/StormOneNon.csv";}
		if (random == 2) {mapName = "maps/StormTwoAble.csv"; notStormMapName = "maps/StormTwoNon.csv";}
		if (random == 3) {mapName = "maps/StormThreeAble.csv"; notStormMapName = "maps/StormThreeNon.csv";}
		bIsEventActive = true;
		eventTime = 100.0f;
	}
	
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	GI->changeMap(mapName, notStormMapName);
	
	ChangeMap();
	
	GetWorldTimerManager().SetTimer(
		delay,
		this,
		&AWorldGenerator::EventFunction,
		eventTime,
		false
	);
}

/** @brief Clears overlays on the given tiles and empties the array. */
void AWorldGenerator::ClearTiles(TArray<AMapTiles*>& Tiles)
{
	for (AMapTiles* Tile : Tiles)
	{
		if (Tile && Tile->MeshComponent)
		{
			Tile->MeshComponent->SetOverlayMaterial(nullptr);
		}
	}
	Tiles.Reset();
}

/** @brief Picks a straight or corner overlay from the direction of the neighbouring path cells. */
UMaterialInterface* AWorldGenerator::GetOverlayFor(int prevX, int prevY, int x, int y, int nextX, int nextY) const
{
	UMaterialInterface* M = nullptr;

	// Straight along X ("up/down" on the map)
	if ((prevX < x && x < nextX) || (prevX > x && x > nextX)) M = OverlayStraightUpDown;
	// Straight along Y ("sideways" on the map)
	if ((prevY < y && y < nextY) || (prevY > y && y > nextY)) M = OverlayStraightSide;
	// Four corners
	if ((prevY == y && prevX < x && nextX == x && nextY > y) || (prevY > y && prevX == x && nextX < x && nextY == y)) M = OverlayTopRightCorner;
	if ((prevY > y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY > y)) M = OverlayTopLeftCorner;
	if ((prevY < y && prevX == x && nextX < x && nextY == y) || (prevY == y && prevX < x && nextX == x && nextY < y)) M = OverlayBottomRightCorner;
	if ((prevY < y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY < y)) M = OverlayBottomLeftCorner;

	return M;
}

/** @brief Paints overlays on the interior cells of Path (excluding the start and goal) and records the painted tiles in OutTiles. */
void AWorldGenerator::DrawPath(const std::vector<std::pair<int, int>>& Path, int StartIndex, TArray<AMapTiles*>& OutTiles)
{
	for (int i = StartIndex + 1; i < (int)Path.size() - 1; i++)
	{
		const int x = Path[i].first;
		const int y = Path[i].second;
		// Index into SpawnedTiles (row-major); assumes the map is 50 columns wide
		const int idx = y + x * 50;
		if (!SpawnedTiles.IsValidIndex(idx)) continue;

		AMapTiles* Tile = SpawnedTiles[idx];
		if (!Tile || !Tile->MeshComponent) continue;

		UMaterialInterface* M = GetOverlayFor(Path[i - 1].first, Path[i - 1].second, x, y,Path[i + 1].first, Path[i + 1].second);
		Tile->MeshComponent->SetOverlayMaterial(M);
		OutTiles.Add(Tile);
	}
}

/** @brief Draws the path preview shown while a port widget is open. */
void AWorldGenerator::PathVisulization(int boatX, int boatY, int goalX, int goalY)
{
	ClearTiles(PathVisualsForNormalTravel);
	ClearTiles(PathVisualsForStormTravel);

	UGameTest2DGameInstance* Inst = Cast<UGameTest2DGameInstance>(GetGameInstance());
	const std::vector<std::vector<int>>& Grid = Inst->Map;

	// Convert world positions to clamped grid coordinates (100 units per cell)
	const int maxX = (int)Grid.size() - 1;
	const int maxY = (int)Grid[0].size() - 1;
	const int xBoat = FMath::Clamp((int)floor(boatX / 100), 0, maxX);
	const int yBoat = FMath::Clamp((int)floor(boatY / 100), 0, maxY);
	const int xGoal = FMath::Clamp((int)floor(goalX / 100), 0, maxX);
	const int yGoal = FMath::Clamp((int)floor(goalY / 100), 0, maxY);

	// Storm-avoiding path first, so the normal path is drawn on top where they overlap
	if (bIsEventActive)
	{
		const std::vector<std::pair<int, int>> path2 = Maps().aStar(Inst->NotStormMap, {xBoat, yBoat}, {xGoal, yGoal});
		DrawPath(path2, 0, PathVisualsForStormTravel);
	}

	const std::vector<std::pair<int, int>> path = Maps().aStar(Grid, {xBoat, yBoat}, {xGoal, yGoal});
	DrawPath(path, 0, PathVisualsForNormalTravel);
}

/** @brief Hands the chosen preview path to the boat and clears the unchosen one. */
void AWorldGenerator::SetBoatPathFinding(Aboat_blueprint* boat, bool bIsStorm)
{
	if (!boat) return;

	// Remove this boat's previous path only
	ClearTiles(boat->PathVisualsForTravel);

	if (bIsStorm)
	{
		ClearTiles(PathVisualsForNormalTravel); // the path that was not chosen
		boat->PathVisualsForTravel = PathVisualsForStormTravel;
		PathVisualsForStormTravel.Reset();      // Reset, NOT ClearTiles: the overlays must stay
	}
	else
	{
		ClearTiles(PathVisualsForStormTravel);
		boat->PathVisualsForTravel = PathVisualsForNormalTravel;
		PathVisualsForNormalTravel.Reset();
	}
	boat->bIsStorm = bIsStorm;
}



/** @brief Spawns the tile actors for every grid cell and paints them. */
void AWorldGenerator::GenerateMap(const std::vector<std::vector<int>>& inGrid)
{	
	
	if (inGrid.empty())
	{
		UE_LOG(LogTemp, Error, TEXT("GenerateMap: Grid is empty!"));
		return;
	}
	
	int rows = inGrid.size();
	int collums = inGrid[0].size();
	
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < collums; j++)
		{
			// Calculate the tile's world position (100 units per cell, at Z = -100)
			FVector Location(
				i*100,
				j*100,
				-100.0f
			);
			// Spawn a tile actor
			FActorSpawnParameters SpawnParams;
			
			AMapTiles* Tile = GetWorld()->SpawnActor<AMapTiles>(
				TileClass,
				Location,
				FRotator::ZeroRotator,
				SpawnParams);
			
			// Store a column-major ID (row + column * rows); materials are applied later in ChangeMap()
			
			if (Tile)
			{
				Tile->TileID = i+j*rows;
				SpawnedTiles.Add(Tile);
			}
		}
	}
	ChangeMap();
}

/** @brief Repaints every tile from the current game-instance map and shows the active storm actors. */
void AWorldGenerator::ChangeMap()
{
	
	std::vector<std::vector<int>> inGrid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
	// Hide all storms; the ones present on the current map are revealed below
	for (AActor* actor : StormActorsArray)
	{
		AStormVisualization* StormActor = Cast<AStormVisualization>(actor);
		if (!StormActor) continue;
		StormActor->SetActorHiddenInGame(true);
	}
	
	for (AMapTiles* Tile : SpawnedTiles)
	{
		if (!Tile)
			continue;
		
		int id = Tile->TileID;
		// Decode the column-major TileID assigned in GenerateMap()
		int row = id % inGrid.size();
		int column = id / inGrid.size();
		
		
		if (Tile)
		{
			int tileType = inGrid[row][column];
			
			// Land tile: pick a coastline material from the four neighbours (positive = water, negative = land)
			if (tileType == -1)
			{
				int TileOver = inGrid[row-1][column];
				int TileUnder = inGrid[row+1][column];
				int TileLeft = inGrid[row][column-1];
				int TileRight = inGrid[row][column+1];
				
				//Center, no coastline
				if (TileOver < 0 && TileUnder < 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//All coastline
				if (TileOver > 0 && TileUnder > 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, AllCoastlineTile);
					
				// Four corners
				// Top Right
				if (TileOver > 0 && TileUnder < 0 && TileLeft < 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandCornerTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Top Left
				if (TileOver > 0 && TileUnder < 0 && TileLeft > 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandCornerTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.75
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Bottom Right
				if (TileOver < 0 && TileUnder > 0 && TileLeft < 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandCornerTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.25
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Bottom left
				if (TileOver < 0 && TileUnder > 0 && TileLeft > 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandCornerTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.5
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				
				// The Four Sides
				//Right side
				if (TileOver < 0 && TileUnder < 0 && TileLeft < 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandSideTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Bottom side
				if (TileOver < 0 && TileUnder > 0 && TileLeft < 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandSideTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.25
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Left side
				if (TileOver < 0 && TileUnder < 0 && TileLeft > 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandSideTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.50
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Top side
				if (TileOver > 0 && TileUnder < 0 && TileLeft < 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandSideTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.75
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				
				//Ocean on Three sides
				//Land to the left
				if (TileOver > 0 && TileUnder > 0 && TileLeft < 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandThreeSidesTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.25
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				
				//Land to the top
				if (TileOver < 0 && TileUnder > 0 && TileLeft > 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandThreeSidesTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.5
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Land to the right
				if (TileOver > 0 && TileUnder > 0 && TileLeft > 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandThreeSidesTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.75
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Land to the bottom
				if (TileOver > 0 && TileUnder < 0 && TileLeft > 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandThreeSidesTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				
				//Ocean on opposite sides
				//Ocean on Top and bottom
				if (TileOver > 0 && TileUnder > 0 && TileLeft < 0 && TileRight < 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandOppositeSidesTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0.25
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				//Ocean on Right and Left
				if (TileOver < 0 && TileUnder < 0 && TileLeft > 0 && TileRight > 0)
				{
					DynamicMaterial = UMaterialInstanceDynamic::Create(LandOppositeSidesTile, this);
					DynamicMaterial->SetScalarParameterValue(
						FName("RotationAngle"),
						0
					);
					Tile->MeshComponent->SetMaterial(0, DynamicMaterial);
				}
				
			}
			// Water tiles: material by travel cost
			if (tileType == 1) Tile->MeshComponent->SetMaterial(0, TileOne);
			if (tileType == 2) Tile->MeshComponent->SetMaterial(0, TileTwo);
			if (tileType == 3) Tile->MeshComponent->SetMaterial(0, TileThree);
			// Storm tile: map the hard-coded storm centre tile IDs to the StormType of the actor to reveal
			if (tileType == 6)
			{
				int StormNumber = 0;
				if (id == 1005)
				{
					StormNumber = 1;
				}
				if (id == 279)
				{
					StormNumber = 2;
				}
				if (id == 578)
				{
					StormNumber = 3;
				}
				
				for (AActor* actor : StormActorsArray)
				{
					AStormVisualization* StormActor = Cast<AStormVisualization>(actor);
					if (!StormActor) continue;
					if (StormActor->StormType == StormNumber)
					{
						StormActor->SetActorHiddenInGame(false);
					}
				}
			}
		}
	}
}

/** @brief Clears both preview path overlays. */
void AWorldGenerator::RemoveOverlayOnMap()
{
	ClearTiles(PathVisualsForNormalTravel);
	ClearTiles(PathVisualsForStormTravel);
}

/** @brief Removes overlays from every spawned tile. */
void AWorldGenerator::ClearAllTiles()
{
	for (AMapTiles* Tile : SpawnedTiles)
	{
		Tile->MeshComponent->SetOverlayMaterial(nullptr);
	}
}


