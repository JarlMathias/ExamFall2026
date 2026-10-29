// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldGenerator.h"
#include "Maps.h"
#include "ViewportInteractionTypes.h"
#include "Engine/Engine.h"
#include "Misc/Paths.h"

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

	// Load the CSV into a 2D integer vector
	std::vector<std::vector<int>> Grid = Maps().inCSV("Mapcsv2.csv");
	
	GenerateMap(Grid);
	
	GetWorldTimerManager().SetTimer(
		delay,
		this,
		&AWorldGenerator::DelayedFunction,
		5.0f,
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

void AWorldGenerator::DelayedFunction()
{
	
	//std::vector<std::vector<int>> Grid = Maps().inCSV("Mapcsv2.csv");
	
	//ChangeMap(Grid);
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
				j*100,
				i*100,
				0.0f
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

