// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_ClickAbleMapArea.h"

#include "C_PortBase.h"
#include "Blueprint/UserWidget.h"
#include "Components/BoxComponent.h"

// Sets default values
ACPP_ClickAbleMapArea::ACPP_ClickAbleMapArea()
{
	PrimaryActorTick.bCanEverTick = false;

	ClickArea = CreateDefaultSubobject<UBoxComponent>(TEXT("ClickArea"));
	RootComponent = ClickArea;
	ClickArea->SetBoxExtent(FVector(5000.0f, 5000.0f, 100.0f));
	ClickArea->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ClickArea->SetCollisionResponseToAllChannels(ECR_Ignore);
	ClickArea->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

}

// Called when the game starts or when spawned
void ACPP_ClickAbleMapArea::BeginPlay()
{
	Super::BeginPlay();
	ClickArea->OnClicked.AddDynamic(this, &ACPP_ClickAbleMapArea::OnMapClicked);
}

void ACPP_ClickAbleMapArea::OnMapClicked(
	UPrimitiveComponent* TouchedComponent,
	FKey ButtonPressed)
{
	if (AC_PortBase::CurrentlyOpenWidget)
	{
		AC_PortBase::CurrentlyOpenWidget->RemoveFromParent();
		AC_PortBase::CurrentlyOpenWidget = nullptr;
	}
}

