/** @file ResourceWidget.cpp
 * @brief Implementation of UResourceWidget. */
#include "ResourceWidget.h"
#include "boat_blueprint.h"
#include "Inventory.h"
#include "WorldGenerator.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

/** @brief Binds UI events, refreshes texts and previews the path from the selected boat. */
void UResourceWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(
			this, &UResourceWidget::OnCloseClicked);
	}
	
	if (TravelButton)
	{
		TravelButton->OnClicked.AddDynamic(
			this, &UResourceWidget::OnTravelClicked);
	}
	
	if (NotStormTravelButton)
	{
		NotStormTravelButton->OnClicked.AddDynamic(
			this, &UResourceWidget::OnNotStormTravelClicked);
	}
	
	if (ResourcePoint && ResourcePoint->Inventory)
	{
		ResourcePoint->Inventory->OnInventoryChanged.AddDynamic(
			this, &UResourceWidget::RefreshInventory);

		RefreshInventory();
	}
	
	RefreshInventory();
	
	// Find the selected boat, and make every boat target this point for path previews
	Aboat_blueprint* boat = nullptr;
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
			FoundBoat->CurrentPortForPath = ResourcePoint;
			if (FoundBoat->currentBoat)
			{
				boat = FoundBoat;
			}
		}
	}
	
	// Draw a path preview from the selected boat to this resource point
	FVector portPos = ResourcePoint->GetTransform().GetLocation();
	FVector boatPos = boat->GetActorLocation();
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen && boat)
	{
		FoundWorldGen->RemoveOverlayOnMap();
		FoundWorldGen->PathVisulization(boatPos.X, boatPos.Y, portPos.X, portPos.Y);
	}
}

/** @brief Unbinds events and clears the path overlay. */
void UResourceWidget::NativeDestruct()
{
	Super::NativeDestruct();
	
	if (ResourcePoint && ResourcePoint->Inventory)
	{
		ResourcePoint->Inventory->OnInventoryChanged.RemoveDynamic(
			this, &UResourceWidget::RefreshInventory);
	}
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen)
	{
		FoundWorldGen->RemoveOverlayOnMap();
	}
}

/** @brief Shows the first stored item's name, description and amount. */
void UResourceWidget::RefreshInventory()
{
	const TArray<FItem>& Items = ResourcePoint->Inventory->GetItems();

	if (Items.Num() == 0)
	{
		return;
	}

	FItem Item = Items[0];
	
	if (!Item.ItemData)
	{
		return;
	}
	
	if (TextName)
	{
		TextName->SetText(
			FText::Format(
				FText::FromString(TEXT("{0}")),
				Item.ItemData->Name
			)
		);
	}
	
	if (TextDescription)
	{
		TextDescription->SetText(
			FText(Item.ItemData->Description)
		);
	}
	
	if (TextAmount)
	{
		TextAmount->SetText(
			FText::Format(
				NSLOCTEXT("Inventory", "ItemAmount", "Amount: {0}"),
				FText::AsNumber(Item.Amount)
			)
		);
	}
}

/** @brief Closes the widget. */
void UResourceWidget::OnCloseClicked()
{
	RemoveFromParent();
}

/** @brief Sends the selected boat here on the regular map. */
void UResourceWidget::OnTravelClicked()
{
	Aboat_blueprint* boat = nullptr;
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);

		if (FoundBoat && FoundBoat->currentBoat)
		{
			boat = FoundBoat;
			break;
		}
	}
	if (!boat)
	{
		return;
	}
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen)
	{
		FoundWorldGen->SetBoatPathFinding(boat, false);
	}
	
	boat->HandleBoatMove(ResourcePoint, false);
}

/** @brief Sends the selected boat here avoiding storms. */
void UResourceWidget::OnNotStormTravelClicked()
{
	Aboat_blueprint* boat = nullptr;
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);

		if (FoundBoat && FoundBoat->currentBoat)
		{
			boat = FoundBoat;
			break;
		}
	}
	if (!boat)
	{
		return;
	}

	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen)
	{
		FoundWorldGen->SetBoatPathFinding(boat, false);
	}
	
	boat->HandleBoatMove(ResourcePoint, true);
}

/** @brief Sets the displayed resource point. */
void UResourceWidget::SetResourcePoint(AC_PortBase* InPort)
{
	ResourcePoint = InPort;
}

/** @brief Re-reads the resource point's inventory into the texts. */
void UResourceWidget::Refresh()
{
	RefreshInventory();
}
