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
	
	/*
	GetWorldTimerManager().SetTimer(
		delay,
		this,
		&AWorldGenerator::DelayedFunction,
		5.0f,
		false
	);
	*/
	//PrintGrid(Grid);
	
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

void AWorldGenerator::DelayedFunction()
{
	
	//std::vector<std::vector<int>> Grid = Maps().inCSV("Mapcsv2.csv");
	
	//ChangeMap(Grid);
	
	//const std::vector<std::pair<int, int>> path = Maps().aStar(Grid, {0,0}, {28,28});
	
	//PathVisulization(path);
}
// do not run this does not work, will crash, think it has something to do with the tarray of spawbed tiles
void AWorldGenerator::PathVisulization(int boatX, int boatY, int goalX, int goalY)
{
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	const std::vector<std::pair<int, int>> path = Maps().aStar(Grid, {0,0}, {28,28});
	
	for (int i = 0; i < path.size(); i++)
	{
		int x = path[i].first;
		int y = path[i].second;
		
		AMapTiles* tile = SpawnedTiles[y+x*50];
		
		tile->MeshComponent->SetMaterial(0, OverlayMaterial);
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
			
			if (Tile)
			{
				Tile->TileID = i+j*rows;
				SpawnedTiles.Add(Tile);
			}
		}
	}
}

void AWorldGenerator::ChangeMap(const std::vector<std::vector<int>>& inGrid)
{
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
		}
	}
}

