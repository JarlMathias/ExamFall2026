// Fill out your copyright notice in the Description page of Project Settings.

/** @file PirateShip.cpp
 * @brief Implementation of APirateShip: hunting AI, movement and cargo theft. */

#include "PirateShip.h"

#include <memory>

#include "boat_blueprint.h"
#include "GameMapsSettings.h"
#include "WorldGenerator.h"
#include "GameTest2DGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

/** @brief Creates the components and binds the overlap handler. */
APirateShip::APirateShip()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetupAttachment(RootComponent);
	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	// Only overlap the boats' click boxes (ECC_GameTraceChannel1)
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_GameTraceChannel1,ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);
	
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(
		this,
		&APirateShip::PirateKill);
}

/** @brief Called when the game starts or when spawned. */
void APirateShip::BeginPlay()
{
	Super::BeginPlay();
}

/** @brief Called every frame. */
void APirateShip::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

/** @brief Paths towards the nearest travelling boat, or waits/dies if pathfinding is not possible. */
void APirateShip::HandleBoatMove()
{
	UGameTest2DGameInstance* GameInstance = Cast<UGameTest2DGameInstance>(GetGameInstance());	
	std::vector<std::vector<int>> Grid = GameInstance->NotStormMap;
	
	// Find the nearest boat that is still travelling (within 10000 units).
	// If none is found, the target stays at the pirate's own location.
	FVector actorLocation = GetActorLocation();
	FVector boatLocation = actorLocation;
	float distance = 10000;
	TArray<AActor*> FoundActors;
	
	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);
		if (!IsValid(FoundBoat)) continue;
		if (FoundBoat)
		{
			if (!FoundBoat->atDestination)
			{
				FVector compare = FoundBoat->GetActorLocation();
				float compDistance = FVector::Dist(actorLocation, compare);
				if (distance>compDistance)
				{
					distance = compDistance;
					boatLocation = compare;
				}
			}
		}
	}
	
	// Convert world positions to tile indices, clamped to the grid
	int xStart = FMath::Clamp(floor(actorLocation.X/100), 0, Grid.size()-1);
	int yStart = FMath::Clamp(floor(actorLocation.Y/100), 0, Grid[0].size()-1);
	
	int xGoal = FMath::Clamp(floor(boatLocation.X/100), 0, Grid.size()-1);
	int yGoal = FMath::Clamp(floor(boatLocation.Y/100), 0, Grid[0].size()-1);
	
	std::pair<int, int> starts = {xStart, yStart};
	std::pair<int, int> goals = {xGoal, yGoal};
	
	// Pirate is on an impassable tile: destroy it
	if (Grid[xStart][yStart] < 0)
	{
		PirateDeathTimer();
		return;
	}
	// Target is on an impassable tile: try again in 1 second
	else if (Grid[xGoal][yGoal] < 0)
	{
		GetWorldTimerManager().SetTimer(
				PirateWait,
				this,
				&APirateShip::HandleBoatMove,
				1.f,
				false
			);
		return;
	}
	else
	{
		// Run A* with a map, a start and an end
		inDirections = Maps().aStar(Grid, starts, goals);

		CurrentDirectionIndex = 1;// start at index 1 to skip the start tile
		boatMove();
	}
}

/** @brief Starts hunting and the death timer. */
void APirateShip::OnSpawn()
{
	HandleBoatMove();
	
	GetWorldTimerManager().SetTimer(
		PirateDeath,
		this,
		&APirateShip::PirateDeathTimer,
		deathTime,
		false
	);
}

/** @brief Destroys the pirate ship. */
void APirateShip::PirateDeathTimer()
{
	Destroy();
}

/** @brief Points ToTurnRot from the current path tile towards the next one. */
void APirateShip::SetPirateRotation()
{
	if ( CurrentDirectionIndex < 1 || CurrentDirectionIndex == inDirections.size())
	{
		return;
	}
	else
	{
		int curX = inDirections[CurrentDirectionIndex - 1].first;
		int curY = inDirections[CurrentDirectionIndex - 1].second;
		int nextX = inDirections[CurrentDirectionIndex].first;
		int nextY = inDirections[CurrentDirectionIndex].second;
			
		FVector NextDirection(
			nextX - curX,
			nextY - curY,
			0
		);

		FRotator TargetRotation = NextDirection.Rotation();

		ToTurnRot = TargetRotation;
	}
}

/** @brief Empties an overlapping boat's inventory, restarts the death timer and clears path tiles. */
void APirateShip::PirateKill(
	UPrimitiveComponent* OverlappedComponent, 
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex, 
	bool bFromSweep, 
	const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}
	
	if (Aboat_blueprint* Boat = Cast<Aboat_blueprint>(OtherActor))
	{
		// Steal all cargo
		Boat->Inventory->AllItemsRemove();

		// Restart the lifetime countdown
		GetWorldTimerManager().SetTimer(
			PirateDeath,
			this,
			&APirateShip::PirateDeathTimer,
			deathTime,
			false
		);
		
		AWorldGenerator* WorldGen = Cast<AWorldGenerator>(
			UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AWorldGenerator::StaticClass())
		);
		
		if (!WorldGen) return;
		
		WorldGen->ClearAllTiles();
	}
}
/** @brief Moves one tile along the path, re-planning periodically. */
void APirateShip::boatMove()
{
	// Re-plan after 5 steps or when the pirate is at the end of its path
	FVector actorLocation = GetActorLocation();
	int flooredX = floor(actorLocation.X/100);
	int flooredY = floor(actorLocation.Y/100);
	
	bool condition1 = CurrentDirectionIndex >= 5;
	bool condition2 = (flooredX == inDirections.back().first && flooredY == inDirections.back().second);
	
	if ( condition1 || condition2)
	{
		// Barely moved (e.g. no target): wait 5 seconds before re-planning
		if (CurrentDirectionIndex <= 2)
		{
			GetWorldTimerManager().SetTimer(
				PirateWait,
				this,
				&APirateShip::HandleBoatMove,
				5.f,
				false
			);
			return;
		}
		else
		{
			HandleBoatMove();
			return;
		}
	};
	
	SetPirateRotation();
	
	// Convert the next path tile from the algorithm into a world location
	int xMoveTo = inDirections[CurrentDirectionIndex].first*100;
	int yMoveTO = inDirections[CurrentDirectionIndex].second*100;
	FVector newLocation = FVector(xMoveTo, yMoveTO, 10);
	
	
	// Move duration scales with the tile cost

	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->NotStormMap;
	
	int cost = Grid
		[inDirections[CurrentDirectionIndex].first]
		[inDirections[CurrentDirectionIndex].second];
	float pirateSpeedCost = pirateSpeed * cost;

	// Advance the index to show that the pirate has moved
	CurrentDirectionIndex++;

	// Latent action info so boatMove is called again when the move completes
	FLatentActionInfo LatentInfo{};
	LatentInfo.CallbackTarget = this;
	LatentInfo.UUID = -1;
	LatentInfo.Linkage = 0;
	LatentInfo.ExecutionFunction = FName("boatMove");
	
	// Move and recursively call this function
	UKismetSystemLibrary::MoveComponentTo(
		GetRootComponent(), 
		newLocation, 
		ToTurnRot, 
		false, 
		false, 
		pirateSpeedCost, 
		true, 
		EMoveComponentAction::Move,
		LatentInfo // runs boatMove again once the move (pirateSpeedCost seconds) finishes
		);
	
}


