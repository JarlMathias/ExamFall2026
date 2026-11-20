// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldGenerator.h"
#include "boat_blueprint.h"
#include "Maps.h"
#include "ViewportInteractionTypes.h"
#include "Engine/Engine.h"
#include "Misc/Paths.h"
#include "GameTest2DGameInstance.h"
#include "Misc/AsyncTaskNotification.h"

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
	
}

// Called every frame
void AWorldGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//Debug
void AWorldGenerator::PrintGrid(
		const std::vector<std::vector<int>>& Grid)
{
	for (int i = 0; i < Grid.size(); i++)
	{
		FString RowString;

		for (int j = 0; j < Grid[i].size(); j++)
		{
			RowString += FString::FromInt(Grid[i][j]) + TEXT(" ");
		}

		GEngine->AddOnScreenDebugMessage(
			-1,
			200.0f,
			FColor::Green,
			RowString
		);
	}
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
		eventTime = FMath::RandRange(1, 2);
	}
	else
	{
		int random = FMath::RandRange(1, 3);
		
		if (random == 1) {mapName = "maps/StormOneAble.csv"; notStormMapName = "maps/StormOneNon.csv";}
		if (random == 2) {mapName = "maps/StormTwoAble.csv"; notStormMapName = "maps/StormTwoNon.csv";}
		if (random == 3) {mapName = "maps/StormThreeAble.csv"; notStormMapName = "maps/StormThreeNon.csv";}
		bIsEventActive = true;
		eventTime = 1000.0f;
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
// do not run this does not work, will crash, think it has something to do with the tarray of spawbed tiles
void AWorldGenerator::PathVisulization(int boatX, int boatY, int goalX, int goalY)
{
	GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			"Path Visulization"
		);
	
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	int xBoat = FMath::Clamp(floor(boatX/100), 0, Grid.size());
	int yBoat = FMath::Clamp(floor(boatY/100), 0, Grid[0].size());
	int xGoal = FMath::Clamp(floor(goalX/100), 0, Grid.size());
	int yGoal = FMath::Clamp(floor(goalY/100), 0, Grid[0].size());
	
	const std::vector<std::pair<int, int>> path = Maps().aStar(Grid, {xBoat,yBoat}, {xGoal,yGoal});
	
	for (int i = 0; i < path.size(); i++)
	{
		int x = path[i].first;
		int y = path[i].second;
		
		/*
		GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			FString::Printf(TEXT("Path Visualization: X = %d, Y = %d"), x, y)
		);
		*/
		AMapTiles* tile = SpawnedTiles[y+x*50];
		
		if (i<1 || i == path.size()-1)
		{
			continue;
		}
		else
		{
			int prevX = path[i-1].first;
			int prevY = path[i-1].second;
			int nextX = path[i+1].first;
			int nextY = path[i+1].second;
			
			// Straight down/up
			if ((prevX < x && x < nextX) || (prevX > x && x > nextX))
			{
				tile->MeshComponent->SetOverlayMaterial(OverlayStraightUpDown);
			}
			// Straight to the side 
			if ((prevY < y && y < nextY) || (prevY > y && y > nextY))
			{
				tile->MeshComponent->SetOverlayMaterial(OverlayStraightSide);
			}
			// Four directions
			if ((prevY == y && prevX < x && nextX == x && nextY > y) || (prevY > y && prevX == x && nextX < x && nextY == y)) // Top right
			{
				tile->MeshComponent->SetOverlayMaterial(OverlayTopRightCorner);
			}
			if ((prevY > y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY > y))// Top left
			{
				tile->MeshComponent->SetOverlayMaterial(OverlayTopLeftCorner);
			}
			if ((prevY < y && prevX == x && nextX < x && nextY == y) || (prevY == y && prevX < x && nextX == x && nextY < y))// Bottom right
			{
				tile->MeshComponent->SetOverlayMaterial(OverlayBottomRightCorner);
			}
			if ((prevY < y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY < y))//Bottom Left corner
			{
				tile->MeshComponent->SetOverlayMaterial(OverlayBottomLeftCorner);
			}
		}
	}
	
	if (bIsEventActive)
	{
		Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->NotStormMap;
		
		const std::vector<std::pair<int, int>> path2 = Maps().aStar(Grid, {xBoat,yBoat}, {xGoal,yGoal});
	
		for (int i = 0; i < path2.size(); i++)
		{
			int x = path2[i].first;
			int y = path2[i].second;
		
			AMapTiles* tile = SpawnedTiles[y+x*50];
		
			if (i<1 || i == path.size()-1)
			{
				continue;
			}
			else
			{
				int prevX = path2[i-1].first;
				int prevY = path2[i-1].second;
				int nextX = path2[i+1].first;
				int nextY = path2[i+1].second;
			
				// Straight down/up
				if ((prevX < x && x < nextX) || (prevX > x && x > nextX))
				{
					tile->MeshComponent->SetOverlayMaterial(OverlayStraightUpDown);
				}
				// Straight to the side 
				if ((prevY < y && y < nextY) || (prevY > y && y > nextY))
				{
					tile->MeshComponent->SetOverlayMaterial(OverlayStraightSide);
				}
				// Four directions
				if ((prevY == y && prevX < x && nextX == x && nextY > y) || (prevY > y && prevX == x && nextX < x && nextY == y)) // Top right
				{
					tile->MeshComponent->SetOverlayMaterial(OverlayTopRightCorner);
				}
				if ((prevY > y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY > y))// Top left
				{
					tile->MeshComponent->SetOverlayMaterial(OverlayTopLeftCorner);
				}
				if ((prevY < y && prevX == x && nextX < x && nextY == y) || (prevY == y && prevX < x && nextX == x && nextY < y))// Bottom right
				{
					tile->MeshComponent->SetOverlayMaterial(OverlayBottomRightCorner);
				}
				if ((prevY < y && prevX == x && nextX > x && nextY == y) || (prevY == y && prevX > x && nextX == x && nextY < y))//Bottom Left corner
				{
					tile->MeshComponent->SetOverlayMaterial(OverlayBottomLeftCorner);
				}
			}
		}
	}
	
}

void AWorldGenerator::GenerateMap(const std::vector<std::vector<int>>& inGrid)
{	
	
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
			
			if (inGrid[i][j] == -1)
			{
				int TileOver = inGrid[i-1][j];
				int TileUnder = inGrid[i+1][j];
				int TileLeft = inGrid[i][j-1];
				int TileRight = inGrid[i][j+1];
				
				//Center, no coastline
				if (TileOver < 0 && TileUnder < 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
					
				// Four corners
				// Top Right
				if (TileOver > 0 && TileUnder < 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Top Left
				if (TileOver > 0 && TileUnder < 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Bottom Right
				if (TileOver < 0 && TileUnder > 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Bottom left
				if (TileOver < 0 && TileUnder > 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
				// The Four Sides
				//Right side
				if (TileOver < 0 && TileUnder < 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Bottom side
				if (TileOver < 0 && TileUnder > 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Left side
				if (TileOver < 0 && TileUnder < 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Top side
				if (TileOver > 0 && TileUnder < 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
				//Ocean on Three sides
				//Land to the left
				if (TileOver > 0 && TileUnder > 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Land to the top
				if (TileOver < 0 && TileUnder > 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Land to the right
				if (TileOver > 0 && TileUnder > 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Land to the bottom
				if (TileOver > 0 && TileUnder < 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
				//Ocean on opposite sides
				//Ocean on Top and bottom
				if (TileOver > 0 && TileUnder > 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Ocean on Right and Left
				if (TileOver < 0 && TileUnder < 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
			}
			if (inGrid[i][j] == 1) Tile->MeshComponent->SetMaterial(0, TileOne);
			if (inGrid[i][j] == 2) Tile->MeshComponent->SetMaterial(0, TileTwo);
			if (inGrid[i][j] == 3) Tile->MeshComponent->SetMaterial(0, TileThree);
			if (inGrid[i][j] == 6) Tile->MeshComponent->SetMaterial(0, StormTile);
			
			if (Tile)
			{
				Tile->TileID = i+j*rows;
				SpawnedTiles.Add(Tile);
			}
		}
	}
}

void AWorldGenerator::ChangeMap()
{
	GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			"ChangeBack"
		);
	
	std::vector<std::vector<int>> inGrid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
	for (AMapTiles* Tile : SpawnedTiles)
	{
		if (!Tile)
			continue;
		
		int row = Tile->TileID % inGrid.size();
		int column = Tile->TileID / inGrid.size();
		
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
					
				// Four corners
				// Top Right
				if (TileOver > 0 && TileUnder < 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Top Left
				if (TileOver > 0 && TileUnder < 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Bottom Right
				if (TileOver < 0 && TileUnder > 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Bottom left
				if (TileOver < 0 && TileUnder > 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
				// The Four Sides
				//Right side
				if (TileOver < 0 && TileUnder < 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Bottom side
				if (TileOver < 0 && TileUnder > 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Left side
				if (TileOver < 0 && TileUnder < 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Top side
				if (TileOver > 0 && TileUnder < 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
				//Ocean on Three sides
				//Land to the left
				if (TileOver > 0 && TileUnder > 0 && TileLeft < 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Land to the top
				if (TileOver < 0 && TileUnder > 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Land to the right
				if (TileOver > 0 && TileUnder > 0 && TileLeft > 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Land to the bottom
				if (TileOver > 0 && TileUnder < 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
				//Ocean on opposite sides
				//Ocean on Top and bottom
				if (TileOver > 0 && TileUnder > 0 && TileLeft < 0 && TileRight < 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				//Ocean on Right and Left
				if (TileOver < 0 && TileUnder < 0 && TileLeft > 0 && TileRight > 0)Tile->MeshComponent->SetMaterial(0, LandCenterTile);
				
			}
			if (tileType == 1) Tile->MeshComponent->SetMaterial(0, TileOne);
			if (tileType == 2) Tile->MeshComponent->SetMaterial(0, TileTwo);
			if (tileType == 3) Tile->MeshComponent->SetMaterial(0, TileThree);
			if (tileType == 6) Tile->MeshComponent->SetMaterial(0, StormTile);
		}
	}
}

void AWorldGenerator::RemoveOverlay()
{
	for (AMapTiles* Tile : SpawnedTiles)
	{
		if (!Tile)continue;
		if (Tile)Tile->MeshComponent->SetOverlayMaterial(nullptr);
	}
}

