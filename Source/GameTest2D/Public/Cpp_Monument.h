// Fill out your copyright notice in the Description page of Project Settings.

/** @file Cpp_Monument.h
 * @brief Clickable monument actor that the player buys and builds to win the game. */
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Cpp_Monument.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class UWinLoseWidget;
class UMonument_Widget;

/** @brief Construction state of the monument. */
UENUM(BlueprintType)
enum class EMonumentState : uint8
{
	UnBuilt,  ///< No purchase has been made yet.
	Building, ///< Paid for; the build timer is running.
	Built     ///< Construction is complete.
};

/** @brief Monument actor that can be purchased with gold and constructed over time.
 * Clicking it opens a price prompt (UMonument_Widget). Once purchased, a build timer runs
 * while the mesh grows vertically; when construction completes the win screen is shown. */
UCLASS()
class GAMETEST2D_API ACpp_Monument : public AActor
{
	GENERATED_BODY()
	
public:	
	/** @brief Creates the root, click box and mesh components. Note: bCanEverTick is false, so Tick() never runs. */
	ACpp_Monument();

	/** @brief Shows the win/lose screen, pauses the game and switches to UI-only input.
	 * @param bWon True to show the win screen, false for the lose screen. */
	UFUNCTION(BlueprintCallable, Category = "Monument")
	void ShowEndScreen(bool bWon);

	/** @brief Gets the normalized construction progress.
	 * @return 0 when unbuilt, the elapsed build-timer fraction while building, 1 when built. */
	UFUNCTION(BlueprintPure, Category = "Monument")
	float GetBuildProgress() const;

	
protected:
	/** @brief Binds the click box's OnClicked event. */
	virtual void BeginPlay() override;

	/** Root scene component that the click box and mesh are attached to. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	USceneComponent* RootComp;
	
	/** Invisible box that receives mouse clicks (blocks only the Visibility channel). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	/** Visual mesh of the monument; has no collision so it doesn't block clicks. Scaled vertically while building. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UStaticMeshComponent* MonumentMesh;
	
	/** Gold cost of building the monument. */
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Monument")
	int32 MonumentPrice = 5000;
	
	/** Widget class used for the win/lose screen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UWinLoseWidget> WinLoseWidgetClass;
	
	/** Active win/lose screen instance, if shown. */
	UPROPERTY(Transient)
	TObjectPtr<UWinLoseWidget> WinLoseWidgetInstance = nullptr;
	
	
	/** Time in seconds it takes to build the monument after purchase. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monument", meta = (ClampMin = "0.1"))
	float BuildTime = 60.0f;
	
	/** Current construction state. */
	UPROPERTY(BlueprintReadOnly, Category = "Monument")
	EMonumentState MonumentState = EMonumentState::UnBuilt;
	
	/** Timer that fires FinishedBuilding() after BuildTime seconds. */
	FTimerHandle BuildTimerHandle;
	/** @brief Called by the build timer; marks the monument as built and shows the win screen. */
	void FinishedBuilding();
	/** @brief Creates the price prompt widget, binds its events to this actor and focuses it. */
	void ShowMonumentPrice();
	/** @brief Deducts the price from the game instance's gold and starts construction if affordable. */
	void ConfirmMonumentPurchase();
	
	/** @brief Opens the price prompt when unbuilt; otherwise closes any open prompt.
	 * @param TouchedComponent The clicked component.
	 * @param ButtonPressed The mouse button used. */
	UFUNCTION()
	void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

	/** @brief Handler for the prompt's OnPurchaseConfirmed event. */
	UFUNCTION()
	void HandlePurchaseConfirmed();

	/** @brief Handler for the prompt's OnCloseRequested event; removes the prompt and restores input. */
	UFUNCTION()
	void HandlePriceWidgetCloseRequested();
	
	/** Widget class used for the price prompt. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monument")
	TSubclassOf<UMonument_Widget> MonumentPriceWidgetClass;
	
	/** Active price prompt instance, or null when closed. */
	UPROPERTY(Transient)
	TObjectPtr<UMonument_Widget> MonumentPriceWidgetInstance;
	
public:	
	/** @brief While building, scales the mesh height with build progress (minimum 0.5). */
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly)
	bool MonumentBuilt = false;
};
