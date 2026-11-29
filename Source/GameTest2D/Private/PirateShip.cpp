// Fill out your copyright notice in the Description page of Project Settings.


#include "PirateShip.h"

#include <memory>

#include "boat_blueprint.h"
#include "GameMapsSettings.h"
#include "WorldGenerator.h"
#include "GameTest2DGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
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
	
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_GameTraceChannel1,ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);
	
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(
		this,
		&APirateShip::PirateKill);
}

// Called when the game starts or when spawned
void APirateShip::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void APirateShip::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APirateShip::HandleBoatMove()
{
	UGameTest2DGameInstance* GameInstance = Cast<UGameTest2DGameInstance>(GetGameInstance());	
	std::vector<std::vector<int>> Grid = GameInstance->NotStormMap;
	
	// Gets the boats position, and make sure they are natural/whole numbers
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
	
	int xStart = FMath::Clamp(floor(actorLocation.X/100), 0, Grid.size()-1);
	int yStart = FMath::Clamp(floor(actorLocation.Y/100), 0, Grid[0].size()-1);
	
	int xGoal = FMath::Clamp(floor(boatLocation.X/100), 0, Grid.size()-1);
	int yGoal = FMath::Clamp(floor(boatLocation.Y/100), 0, Grid[0].size()-1);
	
	std::pair<int, int> starts = {xStart, yStart};
	std::pair<int, int> goals = {xGoal, yGoal};
	
	if (Grid[xStart][yStart] < 0)
	{
		PirateDeathTimer();
		return;
	}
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
		inDirections = Maps().aStar(Grid, starts, goals);
		
		CurrentDirectionIndex = 1;// set the increment to 0
		boatMove();
	}
	// run a* with a map, a start and an end
}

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

void APirateShip::PirateDeathTimer()
{
	Destroy();
}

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
		Boat->Inventory->AllItemsRemove();
		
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
void APirateShip::boatMove()
{
	
	FVector actorLocation = GetActorLocation();
	int flooredX = floor(actorLocation.X/100);
	int flooredY = floor(actorLocation.Y/100);
	
	bool condition1 = CurrentDirectionIndex >= 5;
	bool condition2 = (flooredX == inDirections.back().first && flooredY == inDirections.back().second);
	
	if ( condition1 || condition2)
	{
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
	
	// converts the directions gotten from the algorithm into a usable vector
	int xMoveTo = inDirections[CurrentDirectionIndex].first*100;
	int yMoveTO = inDirections[CurrentDirectionIndex].second*100;
	FVector newLocation = FVector(xMoveTo, yMoveTO, 10);
	
	
	// increases the index to show that the pawn has moved
	
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->NotStormMap;
	
	int cost = Grid
		[inDirections[CurrentDirectionIndex].first]
		[inDirections[CurrentDirectionIndex].second];
	float pirateSpeedCost = pirateSpeed * cost;
	
	CurrentDirectionIndex++;

	// Set up to call the function again
	FLatentActionInfo LatentInfo{};
	LatentInfo.CallbackTarget = this;
	LatentInfo.UUID = -1;
	LatentInfo.Linkage = 0;
	LatentInfo.ExecutionFunction = FName("boatMove");
	
	//Move and recursively call this function
	UKismetSystemLibrary::MoveComponentTo(
		GetRootComponent(), 
		newLocation, 
		ToTurnRot, 
		false, 
		false, 
		pirateSpeedCost, 
		true, 
		EMoveComponentAction::Move,
		LatentInfo // wait 1 second before running the function again
		);
	
}


