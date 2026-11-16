#include "InventoryWidget.h"

#include "boat_blueprint.h"
#include "Inventory.h"
#include "Item.h"
#include "CoreMinimal.h"
#include "ItemWidget.h"
#include "WorldGenerator.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(
			this, &UInventoryWidget::OnCloseClicked);
	}
	
	if (TravelButton)
	{
		TravelButton->OnClicked.AddDynamic(
			this, &UInventoryWidget::OnTravelClicked);
	}

	if (WidgetTitle)
	{
		WidgetTitle->SetText(FText::FromString(PortName));
	}

	if (Port && Port->Inventory)
	{
		Port->Inventory->OnInventoryChanged.AddDynamic(
			this, &UInventoryWidget::RefreshInventory);

		RefreshInventory();
	}
	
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
	
	FVector portPos = Port->GetTransform().GetLocation();
	FVector boatPos = boat->GetActorLocation();
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AWorldGenerator::StaticClass())
				);
	if (FoundWorldGen)
	{
		FoundWorldGen->PathVisulization(boatPos.X, boatPos.Y, portPos.X, portPos.Y);
	}
}

void UInventoryWidget::NativeDestruct()
{
	if (Port && Port->Inventory)
	{
		Port->Inventory->OnInventoryChanged.RemoveDynamic(
			this, &UInventoryWidget::RefreshInventory);
	}
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AWorldGenerator::StaticClass())
				);
	if (FoundWorldGen)
	{
		FoundWorldGen->RemoveOverlay();
	}
	
	Super::NativeDestruct();
}

void UInventoryWidget::RefreshInventory()
{
	if (!Port || !Port->Inventory || !InventoryContainer)
	{
		return;
	}

	InventoryContainer->ClearChildren();

	for (const FItem& Item : Port->Inventory->GetItems())
	{
		AddInventorySlot(Item);
	}
}

void UInventoryWidget::OnCloseClicked()
{
	RemoveFromParent();
}

void UInventoryWidget::OnTravelClicked()
{
	FVector pos = Port->GetTransform().GetLocation();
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
	
	boat->HandleBoatMove(pos.X, pos.Y, false);
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
				GetWorld(),
				AWorldGenerator::StaticClass())
				);
	if (FoundWorldGen)
	{
		FoundWorldGen->RemoveOverlay();
	}
}

void UInventoryWidget::AddInventorySlot(FItem Item)
{
	UItemWidget* ItemSlot = CreateWidget<UItemWidget>(GetOwningPlayer(), ItemWidgetClass);
	
	if (ItemSlot && InventoryContainer)
	{
		ItemSlot->SetItem(Item);
		ItemSlot->SetPort(Port);
		InventoryContainer->AddChild(ItemSlot);
	}
}

void UInventoryWidget::SetPort(AC_PortBase* InPort)
{
	Port = InPort;
}

void UInventoryWidget::SetPortName(FString InName)
{
	PortName = InName;
}

