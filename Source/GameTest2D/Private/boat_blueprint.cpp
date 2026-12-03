/** @file boat_blueprint.cpp
 * @brief Implementation of Aboat_blueprint: selection, A* pathfinding, tile-by-tile movement and hazards. */

#include "boat_blueprint.h"
#include <vector>
#include "WorldGenerator.h"
#include "TimerManager.h"
#include <limits>
#include <Maps.h>
#include "C_PortBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "Blueprint/UserWidget.h"
#include "BoatWidget.h"

TWeakObjectPtr<UUserWidget> Aboat_blueprint::CurrentlyOpenWidget;

/** @brief Creates and configures the boat's components. */
Aboat_blueprint::Aboat_blueprint()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Enable ticking (duplicates the line above)
	PrimaryActorTick.bCanEverTick = true;

	// Create root component
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;

	// Box collision used as the click target
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// Create mesh component
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Clickable through visibility traces, overlaps world-dynamic actors, ignores everything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionObjectType(ECC_GameTraceChannel1);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	BoxCollision->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	BoxCollision->SetGenerateOverlapEvents(true);


	Inventory = CreateDefaultSubobject<UInventory>(TEXT("Inventory"));
}

/** @brief Binds the click handler and resets path visuals. */
void Aboat_blueprint::BeginPlay()
{
	Super::BeginPlay();

	BoxCollision->OnClicked.AddDynamic(this, &Aboat_blueprint::onBoxClicked);
	
	PathVisualsForTravel.Empty();
	
}

/** @brief Called every frame. */
void Aboat_blueprint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

/** @brief Selects this boat, opens its widget and previews the path to the selected port. */
void Aboat_blueprint::onBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	// Sort the inventory before it is shown
	switch (SortType)
	{
	case EItemSortType::CostValue:
		Inventory->Sort(SortByCostValue);
		break;

	case EItemSortType::BaseSellValue:
		Inventory->Sort(SortByBaseSellValue);
		break;

	case EItemSortType::Amount:
		Inventory->Sort(SortByAmount);
		break;
	}

	// Close the previously opened widget, if it is still valid.
	if (CurrentlyOpenWidget.IsValid())
	{
		CurrentlyOpenWidget->RemoveFromParent();
	}

	CurrentlyOpenWidget.Reset();
	// Create and show this boat's widget
	UWorld* World = GetWorld();
	APlayerController* PC = World->GetFirstPlayerController();
	WidgetInstance = CreateWidget<UBoatWidget>(
		PC,
		Widgetclass
	);

	WidgetInstance->SetBoatName(boatName);
	WidgetInstance->SetBoat(this);
	WidgetInstance->AddToViewport();

	CurrentlyOpenWidget = WidgetInstance;

	// Deselect every boat, then select and highlight this one
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);

	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);

		FoundBoat->currentBoat = false;
		FoundBoat->MeshComp->SetOverlayMaterial(nullptr);
	}

	currentBoat = true;
	MeshComp->SetOverlayMaterial(OverlayMaterial);

	// Preview the path from this boat to its selected port
	FVector currentPos = GetActorLocation();
	FVector portPos = FVector(0, 0, 0);
	AC_PortBase* Port = Cast<AC_PortBase>(CurrentPortForPath);
	if (Port)
	{
		portPos = Port->GetActorLocation();
	}
	
	AWorldGenerator* WorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	
	if (WorldGen)
	{
		WorldGen->RemoveOverlayOnMap();
		if (Port)
		{
			WorldGen->PathVisulization(currentPos.X, currentPos.Y, portPos.X, portPos.Y);
		}
	}
}

void Aboat_blueprint::onHotKeyClicked()
{
	// Sort the inventory before it is shown
	switch (SortType)
	{
	case EItemSortType::CostValue:
		Inventory->Sort(SortByCostValue);
		break;

	case EItemSortType::BaseSellValue:
		Inventory->Sort(SortByBaseSellValue);
		break;

	case EItemSortType::Amount:
		Inventory->Sort(SortByAmount);
		break;
	}

	// Close the previously opened widget, if it is still valid.
	if (CurrentlyOpenWidget.IsValid())
	{
		CurrentlyOpenWidget->RemoveFromParent();
	}

	CurrentlyOpenWidget.Reset();
	// Create and show this boat's widget
	UWorld* World = GetWorld();
	APlayerController* PC = World->GetFirstPlayerController();
	WidgetInstance = CreateWidget<UBoatWidget>(
		PC,
		Widgetclass
	);

	WidgetInstance->SetBoatName(boatName);
	WidgetInstance->SetBoat(this);
	WidgetInstance->AddToViewport();

	CurrentlyOpenWidget = WidgetInstance;

	// Deselect every boat, then select and highlight this one
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);

	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);

		FoundBoat->currentBoat = false;
		FoundBoat->MeshComp->SetOverlayMaterial(nullptr);
	}

	currentBoat = true;
	MeshComp->SetOverlayMaterial(OverlayMaterial);

	// Preview the path from this boat to its selected port
	FVector currentPos = GetActorLocation();
	FVector portPos = FVector(0, 0, 0);
	AC_PortBase* Port = Cast<AC_PortBase>(CurrentPortForPath);
	if (Port)
	{
		portPos = Port->GetActorLocation();
	}
	
	AWorldGenerator* WorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	
	if (WorldGen)
	{
		WorldGen->RemoveOverlayOnMap();
		if (Port)
		{
			WorldGen->PathVisulization(currentPos.X, currentPos.Y, portPos.X, portPos.Y);
		}
	}
}

/** @brief Runs A* from the boat's tile to the goal tile and starts moving along the result. */
void Aboat_blueprint::boatDirections(int iteration, const std::vector<std::vector<int>>& inGrid, int inGoalX,
                                     int inGoalY)
{
	// Convert the boat position and the goal from world units to tile indices, clamped to the grid
	FVector actorLocation{GetActorLocation()};
	int xStart = FMath::Clamp(floor(actorLocation.X / 100), 0, inGrid.size() - 1);
	int yStart = FMath::Clamp(floor(actorLocation.Y / 100), 0, inGrid[0].size() - 1);

	int xGoal = FMath::Clamp(floor(inGoalX / 100), 0, inGrid.size() - 1);
	int yGoal = FMath::Clamp(floor(inGoalY / 100), 0, inGrid[0].size() - 1);

	std::pair<int, int> starts = {xStart, yStart};
	std::pair<int, int> goals = {xGoal, yGoal};
	// Cannot pathfind from an impassable tile
	if (inGrid[xStart][yStart] == -1)
	{
		return;
	}
	else
	{
		// Run A* with a map, a start and an end
		inDirections = Maps().aStar(inGrid, starts, goals);

		CurrentDirectionIndex = iteration; // start index into the path (1 skips the start tile)
		boatMove();
	}
}

/** @brief Moves one tile along the path and re-schedules itself through a latent MoveComponentTo. */
void Aboat_blueprint::boatMove()
{
	// Check if the boat has run over any hazard, unless still immune after a recent storm hit
	if (stormOnlyHitOnce < 1)
	{
		CheckTileBoatOn();
	}
	else
	{
		stormOnlyHitOnce--;
	}
	
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
	// Check if the boat has reached the end of the path
	if (CurrentDirectionIndex >= inDirections.size())
	{
		atDestination = true;
		if (AWorldGenerator* WG = Cast<AWorldGenerator>(
			UGameplayStatics::GetActorOfClass(GetWorld(), AWorldGenerator::StaticClass())))
		{
			WG->ClearTiles(PathVisualsForTravel);
		}
		return;
	}
	atDestination = false;
	
	AWorldGenerator* WorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	
	SetBoatRotation();
	boatPathVisuals();
	
	
	// Convert the next path tile from the algorithm into a world location
	int xMoveTo = inDirections[CurrentDirectionIndex].first * 100;
	int yMoveTO = inDirections[CurrentDirectionIndex].second * 100;
	FVector newLocation = FVector(xMoveTo, yMoveTO, 10);
	
	// Move duration scales with the tile cost
	int cost = Grid[inDirections[CurrentDirectionIndex].first][inDirections[CurrentDirectionIndex].second];
	float boatSpeedCost = boatSpeed * cost;
	// Advance the index to show that the pawn has moved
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
		boatSpeedCost,
		true,
		EMoveComponentAction::Move,
		LatentInfo // runs boatMove again once the move (boatSpeedCost seconds) finishes
	);
}

/** @brief Halves the cargo when the boat enters a storm tile (type 6). */
void Aboat_blueprint::CheckTileBoatOn()
{
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
	int curX = inDirections[CurrentDirectionIndex - 1].first;
	int curY = inDirections[CurrentDirectionIndex - 1].second;
	
	int TileType = Grid[curX][curY]; // Grid is the global map from the game instance

	// Storm tile: halve all items and skip hazard checks for the next 4 moves
	if (TileType == 6)
	{
		Inventory->HalfAllItems();
		stormOnlyHitOnce = 4;
	} 
}

/** @brief Sends the boat to a port, optionally pathfinding on the storm-free map. */
void Aboat_blueprint::HandleBoatMove(AC_PortBase* port, bool bAvoidStorm)
{
	UGameTest2DGameInstance* GameInstance = Cast<UGameTest2DGameInstance>(GetGameInstance());

	CurrentPort = port;

	FVector boatPos = port->GetTransform().GetLocation();
	int32 goalX = boatPos.X;
	int32 goalY = boatPos.Y;

	if (bAvoidStorm == true)
	{
		boatDirections(1, GameInstance->NotStormMap, goalX, goalY);
	}
	else boatDirections(1, GameInstance->Map, goalX, goalY);
}

/** @brief Points ToTurnRot from the current path tile towards the next one. */
void Aboat_blueprint::SetBoatRotation()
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

/** @brief Called to bind functionality to input. */
void Aboat_blueprint::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

/** @brief Clears and redraws the remaining travel path. */
void Aboat_blueprint::boatPathVisuals()
{
	
	if ( CurrentDirectionIndex < 1 || CurrentDirectionIndex == inDirections.size())
	{
		return;
	}
	else
	{
		AWorldGenerator* WorldGen = Cast<AWorldGenerator>(
			UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AWorldGenerator::StaticClass())
		);
		
		if (WorldGen)
		{
			WorldGen->ClearTiles(PathVisualsForTravel);
			WorldGen->DrawPath(inDirections, CurrentDirectionIndex, PathVisualsForTravel);
		}
	}
}