// Fill out your copyright notice in the Description page of Project Settings.


/** @file Cpp_Monument.cpp
 * @brief Implementation of ACpp_Monument. */
#include "Cpp_Monument.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "WinLoseWidget.h"
#include "GameTest2DGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Serialization/BulkDataRegistry.h"
#include "Monument_Widget.h"

/** @brief Sets up components and collision for click detection. */
ACpp_Monument::ACpp_Monument()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;


	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	// Create the click box and attach it to the root
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// Only used for traces (no physics) and only blocks the Visibility channel.
	// Mouse clicks trace on Visibility, so this makes the box clickable without colliding with anything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Create the mesh and attach it to the root, no collision so the box gets the clicks
	MonumentMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	MonumentMesh->SetupAttachment(RootComponent);
	MonumentMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}


/** @brief Binds the click handler. */
void ACpp_Monument::BeginPlay()
{
	Super::BeginPlay();
	// The box handles visibility-channel mouse traces; the mesh itself has no collision.
	BoxCollision->OnClicked.AddDynamic(this, &ACpp_Monument::OnBoxClicked);
	
}


/** @brief Opens the price prompt if unbuilt, otherwise closes it. */
void ACpp_Monument::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	// Clicking the monument only opens the price prompt while it is unbuilt.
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


/** @brief Forwards the prompt's confirm event to ConfirmMonumentPurchase(). */
void ACpp_Monument::HandlePurchaseConfirmed()
{
	ConfirmMonumentPurchase();
}

/** @brief Closes the price prompt and restores game-and-UI input. */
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

/** @brief Pays for the monument and starts the build timer. */
void ACpp_Monument::ConfirmMonumentPurchase()
{
	// Ignore repeated confirmations after construction has started.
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
	
	// Construction completion triggers the win screen.
	GetWorldTimerManager().SetTimer(
		BuildTimerHandle,
		this,
		&ACpp_Monument::FinishedBuilding,
		BuildTime,
		false);
}

/** @brief Creates and displays the price prompt. */
void ACpp_Monument::ShowMonumentPrice()
{
	if (MonumentPriceWidgetInstance)
	{
		return; // Avoid creating a second copy of the prompt.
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

/** @brief Completes construction and shows the win screen. */
void ACpp_Monument::FinishedBuilding()
{
	// Mark completion before opening the result screen so progress reports 100%.
	MonumentState = EMonumentState::Built;
	ShowEndScreen(true);
	
	SetActorTickEnabled(false);
	MonumentMesh->SetRelativeScale3D(FVector::OneVector);
}
	
/** @brief Returns build progress in the range [0, 1]. */
float ACpp_Monument::GetBuildProgress() const
{
	// The timer's elapsed fraction drives both Blueprint progress displays and mesh growth.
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
	


/** @brief Displays the win/lose screen and pauses the game. */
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
	
	// Freeze gameplay and direct input to the result screen until the player restarts or quits.
	UGameplayStatics::SetGamePaused(this, true);
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(WinLoseWidgetInstance->TakeWidget());
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;
	
	MonumentBuilt = true;
}



/** @brief Grows the mesh while building. */
void ACpp_Monument::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (MonumentState == EMonumentState::Building)
	{
		// Grow the mesh vertically with build progress; never below half height while building.
		const float BuildProgress = FMath::Max(GetBuildProgress(), 0.5f);
		MonumentMesh->SetRelativeScale3D(FVector(1.f, 1.f, BuildProgress));
	}
}

