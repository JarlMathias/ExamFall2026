#include "C_PortBase.h"
#include "Inventory.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Blueprint/UserWidget.h"



// Static variables have to be defined once in a .cpp file, starts with no widget open
UUserWidget* AC_PortBase::CurrentlyOpenWidget = nullptr;

// Sets default values
AC_PortBase::AC_PortBase()
{
	// Ports don't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// Create the click box and make it the root, so everything else is attached to it
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;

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
	
	boatMove(0,0,setInEditiorGoalX,setInEditiorGoalY);//test to se if it works
	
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
	// Close any port widget that is already open (from this or another port)
	if (CurrentlyOpenWidget)
	{
		CurrentlyOpenWidget->RemoveFromParent();
		CurrentlyOpenWidget = nullptr;
	}

	// No widget class set in the Blueprint, so there is nothing to open
	if (!Widgetclass)
	{
		return;
	}

	// Create the widget and show it on screen.
	// Using GetWorld() makes the first local player the owner of the widget automatically
	WidgetInstance = CreateWidget<UUserWidget>(GetWorld(),Widgetclass);
	if (WidgetInstance)
	{
		WidgetInstance->AddToViewport();
		// Remember it so it can be closed by the next click
		CurrentlyOpenWidget = WidgetInstance;
	}
}

void AC_PortBase::boatMove(int portX, int portY, int goalX, int goalY)
{
	BoatMoveEvent.Broadcast(portX, portY, goalX, goalY);
}


