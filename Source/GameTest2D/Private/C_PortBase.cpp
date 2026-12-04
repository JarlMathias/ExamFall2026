/** @file C_PortBase.cpp
 * @brief Implementation of AC_PortBase: component setup and opening the port widget on click. */

#include "C_PortBase.h"

#include "BoatWidget.h"
#include "boat_blueprint.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "InventoryWidget.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "QuickSort.h"
#include "Kismet/GameplayStatics.h"

// Static variables have to be defined once in a .cpp file, starts with no widget open
TWeakObjectPtr<UUserWidget> AC_PortBase::CurrentlyOpenWidget;

UUserWidget* AC_PortBase::GetCurrentlyOpenWidget()
{
	return CurrentlyOpenWidget.Get();
}

/** @brief Creates and configures the port's components. */
AC_PortBase::AC_PortBase()
{
	// Ports don't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	// Create the click box and attach it to the root component
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// Only used for traces (no physics) and only blocks the Visibility channel.
	// Mouse clicks trace on Visibility, so this makes the box clickable without colliding with anything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Create the mesh and attach it to the root, no collision so the box gets the clicks
	PortMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	PortMesh->SetupAttachment(RootComponent);
	PortMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Inventory = CreateDefaultSubobject<UInventory>(TEXT("Inventory"));
	
	// Maximum port inventory size; change to what the port inventory should be
	Inventory->MaxSize = 100;
}

/** @brief Binds the click handler. */
void AC_PortBase::BeginPlay()
{
	Super::BeginPlay();

	// Run OnBoxClicked whenever the box is clicked.
	// Clicks only work if the player controller has Enable Click Events turned on
	BoxCollision->OnClicked.AddDynamic(this, &AC_PortBase::OnBoxClicked);
}


/** @brief Sorts the inventory and opens this port's widget, replacing any open port widget. */
void AC_PortBase::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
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

    // Get the local player controller.
    UWorld* World = GetWorld();
    APlayerController* PC = World->GetFirstPlayerController();

    // Create the widget with the player controller as its owner.
    WidgetInstance = CreateWidget<UInventoryWidget>(
        PC,
        Widgetclass
    );

    if (!IsValid(WidgetInstance))
    {
        UE_LOG(LogTemp, Error,
            TEXT("Failed to create inventory widget."));
        return;
    }

    WidgetInstance->SetPort(this);
    WidgetInstance->SetPortName(PortName);
    WidgetInstance->AddToViewport();

    CurrentlyOpenWidget = WidgetInstance;
	
	// Refresh all open widgets so they show current data
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	GI->RefreshWidgets();
}

void AC_PortBase::OnHotKeyClicked()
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

	// Get the local player controller.
	UWorld* World = GetWorld();
	APlayerController* PC = World->GetFirstPlayerController();

	// Create the widget with the player controller as its owner.
	WidgetInstance = CreateWidget<UInventoryWidget>(
		PC,
		Widgetclass
	);

	if (!IsValid(WidgetInstance))
	{
		UE_LOG(LogTemp, Error,
			TEXT("Failed to create inventory widget."));
		return;
	}

	WidgetInstance->SetPort(this);
	WidgetInstance->SetPortName(PortName);
	WidgetInstance->AddToViewport();

	CurrentlyOpenWidget = WidgetInstance;
	
	// Refresh all open widgets so they show current data
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	GI->RefreshWidgets();
}
