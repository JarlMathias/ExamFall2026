// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_ClickAbleMapArea.h"

#include "C_PortBase.h"
#include "Blueprint/UserWidget.h"
#include "Components/BoxComponent.h"

// Sets default values
ACPP_ClickAbleMapArea::ACPP_ClickAbleMapArea()
{
	// Doesn't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// Create the click box and make it the root
	ClickArea = CreateDefaultSubobject<UBoxComponent>(TEXT("ClickArea"));
	RootComponent = ClickArea;
	// Half size of the box, so this covers 10000 x 10000 units (the whole map)
	ClickArea->SetBoxExtent(FVector(5000.0f, 5000.0f, 100.0f));
	// Only used for traces (no physics), and only blocks the Visibility channel that mouse clicks use
	ClickArea->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ClickArea->SetCollisionResponseToAllChannels(ECR_Ignore);
	ClickArea->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

}

// Called when the game starts or when spawned
void ACPP_ClickAbleMapArea::BeginPlay()
{
	Super::BeginPlay();
	// Run OnMapClicked whenever the box is clicked
	ClickArea->OnClicked.AddDynamic(this, &ACPP_ClickAbleMapArea::OnMapClicked);
}

void ACPP_ClickAbleMapArea::OnMapClicked(
	UPrimitiveComponent* TouchedComponent,
	FKey ButtonPressed)
{
	// If a port widget is open, close it
	// (CurrentlyOpenWidget is static in AC_PortBase, so it's shared between all ports)
	if (AC_PortBase::CurrentlyOpenWidget)
	{
		AC_PortBase::CurrentlyOpenWidget->RemoveFromParent();
		AC_PortBase::CurrentlyOpenWidget = nullptr;
	}
}

