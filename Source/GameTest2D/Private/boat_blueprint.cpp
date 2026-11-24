#include "boat_blueprint.h"
#include <vector>
#include "TimerManager.h"
#include <limits>
#include <Maps.h>
#include "C_PortBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "WorldGenerator.h"
#include "Blueprint/UserWidget.h"
#include "BoatWidget.h"

TWeakObjectPtr<UUserWidget> Aboat_blueprint::CurrentlyOpenWidget;



// Sets default values
Aboat_blueprint::Aboat_blueprint()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Enable ticking
	PrimaryActorTick.bCanEverTick = true;

	// Create root component
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// Create mesh component
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionObjectType(ECC_GameTraceChannel1);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	BoxCollision->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	BoxCollision->SetGenerateOverlapEvents(true);


	Inventory = CreateDefaultSubobject<UInventory>(TEXT("Inventory"));
}

// Called when the game starts or when spawned
void Aboat_blueprint::BeginPlay()
{
	Super::BeginPlay();

	BoxCollision->OnClicked.AddDynamic(this, &Aboat_blueprint::onBoxClicked);
	
	PathVisualsForTravel.Empty();
	
}

// Called every frame
void Aboat_blueprint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void Aboat_blueprint::onBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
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

// Sets how long the path is and runs the move function
void Aboat_blueprint::boatDirections(int iteration, const std::vector<std::vector<int>>& inGrid, int inGoalX,
                                     int inGoalY)
{
	// Gets the boats position, and make sure they are natural/whole numbers
	FVector actorLocation{GetActorLocation()};
	int xStart = FMath::Clamp(floor(actorLocation.X / 100), 0, inGrid.size() - 1);
	int yStart = FMath::Clamp(floor(actorLocation.Y / 100), 0, inGrid[0].size() - 1);

	int xGoal = FMath::Clamp(floor(inGoalX / 100), 0, inGrid.size() - 1);
	int yGoal = FMath::Clamp(floor(inGoalY / 100), 0, inGrid[0].size() - 1);

	std::pair<int, int> starts = {xStart, yStart};
	std::pair<int, int> goals = {xGoal, yGoal};
	if (inGrid[xStart][yStart] == -1)
	{
		return;
	}
	else
	{
		inDirections = Maps().aStar(inGrid, starts, goals);

		CurrentDirectionIndex = iteration; // set the increment to 0
		boatMove();
	}
	// run a* with a map, a start and an end
}

void Aboat_blueprint::boatMove()
{

	//Checks if the boat has run over any hazard
	if (stormOnlyHitOnce < 1)
	{
		CheckTileBoatOn();
	}
	else
	{
		stormOnlyHitOnce--;
	}
	
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
	// checks if the boat has reached the end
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
	
	
	// converts the directions gotten from the algorithm into a usable vector
	int xMoveTo = inDirections[CurrentDirectionIndex].first * 100;
	int yMoveTO = inDirections[CurrentDirectionIndex].second * 100;
	FVector newLocation = FVector(xMoveTo, yMoveTO, 10);
	
	int cost = Grid[inDirections[CurrentDirectionIndex].first][inDirections[CurrentDirectionIndex].second];
	float boatSpeedCost = boatSpeed * cost;
	// increases the index to show that the pawn has moved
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
		boatSpeedCost,
		true,
		EMoveComponentAction::Move,
		LatentInfo // wait 1 second before running the function again
	);
}

void Aboat_blueprint::CheckTileBoatOn()
{
	std::vector<std::vector<int>> Grid = Cast<UGameTest2DGameInstance>(GetGameInstance())->Map;
	
	int curX = inDirections[CurrentDirectionIndex - 1].first;
	int curY = inDirections[CurrentDirectionIndex - 1].second;
	
	int TileType = Grid[curX][curY]; //Need to change the grid to the global map grid

	if (TileType == 6)
	{
		Inventory->HalfAllItems();
		stormOnlyHitOnce = 4;
	} 
}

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

// Called to bind functionality to input
void Aboat_blueprint::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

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