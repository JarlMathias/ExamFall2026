// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldGenerator.h"
#include "boat_blueprint.h"
#include "Maps.h"
#include "Engine/Engine.h"
#include "Misc/Paths.h"
#include "GameTest2DGameInstance.h"

// Sets default values
AWorldGenerator::AWorldGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
}

// Called when the game starts or when spawned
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
	
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AStormVisualization::StaticClass(), StormActorsArray);
	
}

// Called every frame
void AWorldGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWorldGenerator::EventFunction()
{
	
	FString mapName = "maps/DefaultMap.csv";
	FString notStormMapName = "maps/DefaultMap.csv";
	
	if (bIsEventActive)
	{
		mapName = "maps/DefaultMap.csv"; 
		notStormMapName = "maps/DefaultMap.csv";
		bIsEventActive = false;
		eventTime = FMath::RandRange(100, 200);
	}
	else
	{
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

UMaterialInterface* AWorldGenerator::GetOverlayFor(int prevX, int prevY, int x, int y, int nextX, int nextY) const
{
	UMaterialInterface* M = nullptr;

	// Straight down/up
	if ((prevX < x && x < nextX) || (prevX > x && x > nextX)) M = OverlayStraightUpDown;
	// Straight to the side
	if ((prevY < y && y < nextY) || (prevY > y && y > nextY)) M = OverlayStraightSide;
	// Four corners
	if ((prevY == y && prevX < x && nextX == x && nextY > y) || (prevY > y && prevX == x && nextX < x && nextY == y)) M = OverlayTopRightCorner;
	if ((prevY > y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY > y)) M = OverlayTopLeftCorner;
	if ((prevY < y && prevX == x && nextX < x && nextY == y) || (prevY == y && prevX < x && nextX == x && nextY < y)) M = OverlayBottomRightCorner;
	if ((prevY < y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY < y)) M = OverlayBottomLeftCorner;

	return M;
}

// and records the tiles it painted in OutTiles.
void AWorldGenerator::DrawPath(const std::vector<std::pair<int, int>>& Path, int StartIndex, TArray<AMapTiles*>& OutTiles)
{
	for (int i = StartIndex + 1; i < (int)Path.size() - 1; i++)
	{
		const int x = Path[i].first;
		const int y = Path[i].second;
		const int idx = y + x * 50;
		if (!SpawnedTiles.IsValidIndex(idx)) continue;

		AMapTiles* Tile = SpawnedTiles[idx];
		if (!Tile || !Tile->MeshComponent) continue;

		UMaterialInterface* M = GetOverlayFor(Path[i - 1].first, Path[i - 1].second, x, y,Path[i + 1].first, Path[i + 1].second);
		Tile->MeshComponent->SetOverlayMaterial(M);
		OutTiles.Add(Tile);
	}
}

// Preview shown while a port widget is open
void AWorldGenerator::PathVisulization(int boatX, int boatY, int goalX, int goalY)
{
	ClearTiles(PathVisualsForNormalTravel);
	ClearTiles(PathVisualsForStormTravel);

	UGameTest2DGameInstance* Inst = Cast<UGameTest2DGameInstance>(GetGameInstance());
	const std::vector<std::vector<int>>& Grid = Inst->Map;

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
			//spawn tiles map tiles
			// Calculate the tile's world position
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
			
			// Set the Material for the spawned tile
			
			if (Tile)
			{
				Tile->TileID = i+j*rows;
				SpawnedTiles.Add(Tile);
			}
		}
	}
	ChangeMap();
}

void AWorldGenerator::ChangeMap()
{
	
	std::vector<std::vector<int>> inGrid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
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
		int row = id % inGrid.size();
		int column = id / inGrid.size();
		
		
		if (Tile)
		{
			int tileType = inGrid[row][column];
			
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
			if (tileType == 1) Tile->MeshComponent->SetMaterial(0, TileOne);
			if (tileType == 2) Tile->MeshComponent->SetMaterial(0, TileTwo);
			if (tileType == 3) Tile->MeshComponent->SetMaterial(0, TileThree);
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

void AWorldGenerator::RemoveOverlayOnMap()
{
	ClearTiles(PathVisualsForNormalTravel);
	ClearTiles(PathVisualsForStormTravel);
}

void AWorldGenerator::ClearAllTiles()
{
	for (AMapTiles* Tile : SpawnedTiles)
	{
		Tile->MeshComponent->SetOverlayMaterial(nullptr);
	}
}


