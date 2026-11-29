#include "GameTest2DGameInstance.h"

#include "BoatWidget.h"
#include "InventoryWidget.h"
#include "PirateShip.h"
#include "ResourceWidget.h"
#include "SkillTree.h"


void UGameTest2DGameInstance::Init()
{
	Super::Init();
	
	Map = Maps().inCSV("maps/DefaultMap.csv");
	NotStormMap = Maps().inCSV("maps/DefaultMap.csv");
	
	SkillTree = NewObject<USkillTree>(this);

	SkillTree->BuildTree(this);
	
	Gold = 100;
}

void UGameTest2DGameInstance::IncreaseSellPrice(FName ItemID, float Percentage)
{
	// Create initial multiplier at 100% if it does not exist already
    	float& Multiplier = SellPriceMultipliers.FindOrAdd(ItemID, 1.0f);
    	
    	// Convert percentage to multiplier
    	Multiplier *= 1.0f + (Percentage / 100.0f);
}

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

void UGameTest2DGameInstance::ResetGameData()
{
	Gold = 100;
	GlobalBoatSpeed = 1.0f;
	GlobalBoatCapacity = 10;
	SkillTree->Reset();
	// reset every other variable here
}

void UGameTest2DGameInstance::changeMap(FString mapName, FString notStormMapName)
{
	Map = Maps().inCSV(mapName);
	NotStormMap = Maps().inCSV(notStormMapName);
}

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

void UGameTest2DGameInstance::SpawnBoat()
{
	Aboat_blueprint* boat = GetWorld()->SpawnActor<Aboat_blueprint>(
			BoatClass, 
			FVector(0, 0, 0), 
			FRotator(0, 0, 0)
			);
	
	Boats.Add(boat);
	
	if (boat)
	{
		boat->boatSpeed = GlobalBoatSpeed;
	}
}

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
