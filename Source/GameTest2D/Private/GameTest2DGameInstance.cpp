/** @file GameTest2DGameInstance.cpp
 * @brief Implementation of UGameTest2DGameInstance. */
#include "GameTest2DGameInstance.h"
#include "BoatWidget.h"
#include "InventoryWidget.h"
#include "PirateShip.h"
#include "ResourceWidget.h"
#include "SkillTree.h"
#include "C_PortBase.h"
#include "EngineUtils.h"


/** @brief Initializes maps, skill tree and starting gold. */
void UGameTest2DGameInstance::Init()
{
	Super::Init();
	
	Map = Maps().inCSV("maps/DefaultMap.csv");
	NotStormMap = Maps().inCSV("maps/DefaultMap.csv");
	
	SkillTree = NewObject<USkillTree>(this);

	SkillTree->BuildTree(this);
}

void UGameTest2DGameInstance::OnStart()
{
	Super::OnStart();

	UWorld* World = GetWorld();
	if (!World) return;

	Ports.Empty();

	for (TActorIterator<AC_PortBase> It(World); It; ++It)
	{
		Ports.Add(*It);
	}

	Ports.Sort([](const AC_PortBase& A, const AC_PortBase& B)
	{
		return A.GetClass() == AC_PortBase::StaticClass()
			&& B.GetClass() != AC_PortBase::StaticClass();
	});
}

/** @brief Multiplies an item's sell-price multiplier by (1 + Percentage/100). */
void UGameTest2DGameInstance::IncreaseSellPrice(FName ItemID, float Percentage)
{
	// Create initial multiplier at 100% if it does not exist already
    	float& Multiplier = SellPriceMultipliers.FindOrAdd(ItemID, 1.0f);
    	
    	// Convert percentage to multiplier
    	Multiplier *= 1.0f + (Percentage / 100.0f);
}

/** @brief Returns the item's sell-price multiplier (1.0 if unmodified). */
float UGameTest2DGameInstance::GetSellPriceMultiplier(FName ItemID) const
{
	const float* Multiplier = SellPriceMultipliers.Find(ItemID);
    	
    	// Return 1.0 if item has never been modified.
    	if (Multiplier == nullptr)
    	{
    		return 1.0f;
    	}
    	
    	return *Multiplier;
}

/** @brief Restores starting values of global game data. */
void UGameTest2DGameInstance::ResetGameData()
{
	Gold = 100;
	GlobalBoatSpeed = 1.0f;
	GlobalBoatCapacity = 10;
	SkillTree->Reset();
	// reset every other variable here
}

/** @brief Reloads Map and NotStormMap from the given CSV files. */
void UGameTest2DGameInstance::changeMap(FString mapName, FString notStormMapName)
{
	Map = Maps().inCSV(mapName);
	NotStormMap = Maps().inCSV(notStormMapName);
}

/** @brief Spawns a pirate ship if the gold threshold is exceeded. */
void UGameTest2DGameInstance::GoldUpdate()
{
	if (Gold > 1000*PiratesSpawned)
	{
		APirateShip* Pirate = GetWorld()->SpawnActor<APirateShip>(
			PirateShipClass, 
			FVector(1300, 600, 100), 
			FRotator(0, 0, 0)
			);
		
		Pirate->OnSpawn();
		PiratesSpawned++;
	}
}

/** @brief Spawns and registers a new boat. */
void UGameTest2DGameInstance::SpawnBoat()
{
	Aboat_blueprint* boat = GetWorld()->SpawnActor<Aboat_blueprint>(
			BoatClass, 
			FVector(1500, 1700, 0), 
			FRotator(0, 0, 0)
			);
	
	Boats.Add(boat);// Updates the array of boats
	
	if (boat)
	{
		//Sets the spawned boat's settings
		boat->boatID = Boats.Num();//Assigns the boat the correct ID
		boat->boatSpeed = GlobalBoatSpeed;//Make sure the boat has the correct speed
		boat->Inventory->MaxSize = GlobalBoatCapacity;// Make sure the boat has the correct capacity
		boat->onHotKeyClicked();//auto assigns the boat you purchased to be selected
		// sets the right materials for the correct boat
		if (boat->boatID == 1){boat->boatMaterial = BoatMaterial1;}
		else if (boat->boatID == 2){boat->boatMaterial = BoatMaterial2;}
		else if (boat->boatID == 3){boat->boatMaterial = BoatMaterial3;}
		else if (boat->boatID == 4){boat->boatMaterial = BoatMaterial4;}
	}
}

/** @brief Pushes GlobalBoatSpeed to all boats in the world. */
void UGameTest2DGameInstance::UpdateBoatSpeed()
{
		GEngine->AddOnScreenDebugMessage(
		-1,
		2.0f,
		FColor::Green,
		"Run BoatSpeed"
	);
	TArray<AActor*> FoundActors;
	
	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
		);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);
		if (FoundBoat)
		{
			GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			FoundBoat->GetName()
			);
			FoundBoat->boatSpeed = GlobalBoatSpeed;
		}
	}
}

/** @brief Pushes GlobalBoatCapacity to all boat inventories in the world. */
void UGameTest2DGameInstance::UpdateBoatCapacity()
{
	GEngine->AddOnScreenDebugMessage(
		-1,
		2.0f,
		FColor::Green,
		"Run BoatCapacity"
	);
	TArray<AActor*> FoundActors;
	
	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
		);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);
		if (FoundBoat)
		{
			GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			FoundBoat->GetName()
			);
			FoundBoat->Inventory->MaxSize = GlobalBoatCapacity;
		}
	}	
}

/** @brief Refreshes any open boat or port widget. */
void UGameTest2DGameInstance::RefreshWidgets()
{
	if (Aboat_blueprint::CurrentlyOpenWidget.IsValid())
	{
		UBoatWidget* Widget = Cast<UBoatWidget>(
			Aboat_blueprint::CurrentlyOpenWidget.Get()
		);

		if (Widget)
		{
			Widget->Refresh();
		}
	}
	
	if (AC_PortBase::CurrentlyOpenWidget.IsValid())
	{
		UUserWidget* Widget = AC_PortBase::CurrentlyOpenWidget.Get();

		if (UInventoryWidget* InventoryWidget = Cast<UInventoryWidget>(Widget))
		{
			InventoryWidget->Refresh();
		}
		else if (UResourceWidget* ResourceWidget = Cast<UResourceWidget>(Widget))
		{
			ResourceWidget->Refresh();
		}
	}
}

UUserWidget* UGameTest2DGameInstance::GetCurrentlyOpenWidget()
{
	return AC_PortBase::GetCurrentlyOpenWidget();
}