#include "C_PortBase.h"


#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Blueprint/UserWidget.h"



// Static variables have to be defined once in a .cpp file, starts with no widget open
UUserWidget* AC_PortBase::CurrentlyOpenWidget = nullptr;

void AC_PortBase::AddItem(const FItem& Item, int32 Amount)
{
	// Adding 0 or a negative amount makes no sense, so do nothing
	if (Amount <= 0) return;

	// FindByPredicate returns a pointer to the first item with the same name, or nullptr if there is none
	if (FItem* Existing = Items.FindByPredicate([&](const FItem& I) { return I.Name == Item.Name; })){
		// The port already has this item, so add to the stack
		Existing->Amount += Amount;
	} else
	{
		// New item, copy it and use the given amount instead of the one stored in Item
		FItem NewItem = Item;
		NewItem.Amount = Amount;
		Items.Add(NewItem);
	}
	// Tell anything listening (like the widget) that the inventory changed
	OnInventoryChanged.Broadcast();
}


bool AC_PortBase::RemoveItem(const FString& ItemName, int32 Amount)
{
	// IndexOfByPredicate returns the position of the item in the array, or INDEX_NONE (-1) if it isn't there
	const int32 Index = Items.IndexOfByPredicate([&](const FItem& I) { return I.Name == ItemName; });
	// Fail if the item doesn't exist, the amount is invalid, or the port doesn't have enough
	if (Index == INDEX_NONE || Amount <= 0 || Items[Index].Amount < Amount) return false;

	// Take the amount off, and remove the item from the list completely if none are left
	Items[Index].Amount -= Amount;
	if (Items[Index].Amount <= 0) Items.RemoveAt(Index);

	// Tell anything listening (like the widget) that the inventory changed
	OnInventoryChanged.Broadcast();
	return true;
}

int32 AC_PortBase::GetItemAmount(const FString& ItemName) const
{
	// Find the item by name, return its amount if found and 0 if not
	const FItem* Found = Items.FindByPredicate([&](const FItem& I) { return I.Name == ItemName; });
	return Found ? Found->Amount : 0;
}

// Sets default values
AC_PortBase::AC_PortBase()
{
	// Ports don't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// Create the click box and make it the root, so everything else is attached to it
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;

	// Only used for traces (no physics), and only blocks the Visibility channel.
	// Mouse clicks trace on Visibility, so this makes the box clickable without colliding with anything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Create the mesh and attach it to the box, no collision so the box gets the clicks
	PortMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	PortMesh->SetupAttachment(RootComponent);
	PortMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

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
