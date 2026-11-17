// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldGenerator.h"
#include "boat_blueprint.h"
#include "Maps.h"
#include "ViewportInteractionTypes.h"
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
		int random = 1;
		//random=FMath::RandRange(1, 3);
		
		if (random == 1) {mapName = "maps/StormOneAble.csv"; notStormMapName = "maps/StormOneNon.csv";}
		//if (random == 2) {mapName = "maps/mapcsv.csv"; notStormMapName = "maps/mapcsv.csv";}
		//if (random == 3) {mapName = "maps/mapcsv.csv"; notStormMapName = "maps/mapcsv.csv";}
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
			"PathVisulization"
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
		
		AMapTiles* tile = SpawnedTiles[y+x*50];
		
		
		tile->MeshComponent->SetOverlayMaterial(OverlayMaterial);

	}
	
	if (bIsEventActive)
	{
		Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->NotStormMap;
		
		const std::vector<std::pair<int, int>> path2 = Maps().aStar(Grid, {xBoat,yBoat}, {xGoal,yGoal});
	
		for (int i = 0; i < path.size(); i++)
		{
			int x = path[i].first;
			int y = path[i].second;
		
			AMapTiles* tile = SpawnedTiles[y+x*50];
		
			tile->MeshComponent->SetOverlayMaterial(OverlayMaterial);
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
			
			if (inGrid[i][j] == -1) Tile->MeshComponent->SetMaterial(0, TileNegative);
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
			
			if (tileType == -1) Tile->MeshComponent->SetMaterial(0, TileNegative);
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

