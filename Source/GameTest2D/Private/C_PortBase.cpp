#include "C_PortBase.h"

#include "BoatWidget.h"
#include "boat_blueprint.h"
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

// Sets default values
AC_PortBase::AC_PortBase()
{
	// Ports don't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	// Create the click box and make it the root, so everything else is attached to it
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// Only used for traces (no physics) and only blocks the Visibility channel.
	// Mouse clicks trace on Visibility, so this makes the box clickable without colliding with anything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Create the mesh and attach it to the box, no collision so the box gets the clicks
	PortMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	PortMesh->SetupAttachment(RootComponent);
	PortMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Inventory = CreateDefaultSubobject<UInventory>(TEXT("Inventory"));
	
	// Change to what port inventory should be
	Inventory->MaxSize = 100;
}

// Called when the game starts or when spawned
void AC_PortBase::BeginPlay()
{
	Super::BeginPlay();

	// Run OnBoxClicked whenever the box is clicked.
	// Clicks only work if the player controller has Enable Click Events turned on
	BoxCollision->OnClicked.AddDynamic(this, &AC_PortBase::OnBoxClicked);
}


void AC_PortBase::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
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

    // Check that this port has a widget class assigned.
    if (!Widgetclass)
    {
        UE_LOG(LogTemp, Error,
            TEXT("%s: Widgetclass is not set!"),
            *GetName());
        return;
    }

    // Get the local player controller.
    UWorld* World = GetWorld();
    if (!World)
    {
        UE_LOG(LogTemp, Error, TEXT("World is invalid."));
        return;
    }

    APlayerController* PC = World->GetFirstPlayerController();
    if (!PC)
    {
        UE_LOG(LogTemp, Error,
            TEXT("No PlayerController found."));
        return;
    }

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
}