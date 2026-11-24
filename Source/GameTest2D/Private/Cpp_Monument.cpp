// Fill out your copyright notice in the Description page of Project Settings.


#include "Cpp_Monument.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "WinLoseWidget.h"
#include "GameTest2DGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Serialization/BulkDataRegistry.h"
#include "Monument_Widget.h"

// Sets default values
ACpp_Monument::ACpp_Monument()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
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
	MonumentMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	MonumentMesh->SetupAttachment(RootComponent);
	MonumentMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}


// Called when the game starts or when spawned
void ACpp_Monument::BeginPlay()
{
	Super::BeginPlay();
	BoxCollision->OnClicked.AddDynamic(this, &ACpp_Monument::OnBoxClicked);
	
}


void ACpp_Monument::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	// Clicking the monument only opens the price prompt.
	if (MonumentState == EMonumentState::UnBuilt)
	{
		ShowMonumentPrice();
	}
	else if (MonumentPriceWidgetInstance)
	{
		MonumentPriceWidgetInstance->RemoveFromParent();
		MonumentPriceWidgetInstance = nullptr;
	}
}


void ACpp_Monument::HandlePurchaseConfirmed()
{
	ConfirmMonumentPurchase();
}

void ACpp_Monument::HandlePriceWidgetCloseRequested()
{
	if (MonumentPriceWidgetInstance)
	{
		MonumentPriceWidgetInstance->RemoveFromParent();
		MonumentPriceWidgetInstance = nullptr;
	}

	if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
	{
		PC->SetInputMode(FInputModeGameAndUI());
		PC->bShowMouseCursor = true;
	}
}

void ACpp_Monument::ConfirmMonumentPurchase()
{
	if (MonumentState != EMonumentState::UnBuilt) return;

	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(UGameplayStatics::GetGameInstance(this));
	if (!GI) return;

	if (GI->Gold < MonumentPrice)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough gold"));
		return;
	}
	
	GI->Gold -= MonumentPrice;
	if (MonumentPriceWidgetInstance)
	{
		MonumentPriceWidgetInstance->RemoveFromParent();
		MonumentPriceWidgetInstance = nullptr;
	}
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->SetInputMode(FInputModeGameAndUI());
		PC->bShowMouseCursor = true;
	}

	MonumentState = EMonumentState::Building;
	SetActorTickEnabled(true);
	
	
	//Win when build timer is done
	GetWorldTimerManager().SetTimer(
		BuildTimerHandle,
		this,
		&ACpp_Monument::FinishedBuilding,
		BuildTime,
		false);
}

void ACpp_Monument::ShowMonumentPrice()
{
	if (MonumentPriceWidgetInstance)
	{
		return; // Already open
	}

	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	if (!PC || !MonumentPriceWidgetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: MonumentPriceWidgetClass is not set"), *GetName());
		return;
	}

	MonumentPriceWidgetInstance = CreateWidget<UMonument_Widget>(PC, MonumentPriceWidgetClass);
	if (MonumentPriceWidgetInstance)
	{
		MonumentPriceWidgetInstance->SetPrice(MonumentPrice);
		MonumentPriceWidgetInstance->OnPurchaseConfirmed.AddUniqueDynamic(
			this, &ACpp_Monument::HandlePurchaseConfirmed);
		MonumentPriceWidgetInstance->OnCloseRequested.AddUniqueDynamic(
			this, &ACpp_Monument::HandlePriceWidgetCloseRequested);
		MonumentPriceWidgetInstance->AddToViewport();
		PC->bShowMouseCursor = true;
		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(MonumentPriceWidgetInstance->TakeWidget());
		PC->SetInputMode(InputMode);
	}
}

void ACpp_Monument::FinishedBuilding()
{
	MonumentState = EMonumentState::Built;
	ShowEndScreen(true);
	
	SetActorTickEnabled(false);
	MonumentMesh->SetRelativeScale3D(FVector::OneVector);
}
	
float ACpp_Monument::GetBuildProgress() const
{
	switch (MonumentState)
	{
	case EMonumentState::Built:
		return 1.f;
	case EMonumentState::Building:
		return FMath::Clamp(
			GetWorldTimerManager().GetTimerElapsed(
			BuildTimerHandle) / BuildTime,
			0.f,
			1.f);
	default:
		return 0.f;
	}
}
	


void ACpp_Monument::ShowEndScreen(bool bWon)
{
	if (!WinLoseWidgetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: WinLoseWidgetClass is not set"), *GetName());
		return;
	}
	
	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	if (!PC) return;
	
	WinLoseWidgetInstance = CreateWidget<UWinLoseWidget>(PC, WinLoseWidgetClass);
	if (!WinLoseWidgetInstance) return;
	
	WinLoseWidgetInstance->SetResult(bWon);
	WinLoseWidgetInstance->AddToViewport(100);
	
	UGameplayStatics::SetGamePaused(this, true);
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(WinLoseWidgetInstance->TakeWidget());
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;
}



// Called every frame
void ACpp_Monument::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (MonumentState == EMonumentState::Building)
	{
		const float BuildProgress = FMath::Max(GetBuildProgress(), 0.5f);
		MonumentMesh->SetRelativeScale3D(FVector(1.f, 1.f, BuildProgress));
	}
}

