// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "CPP_ClickAbleMapArea.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

// A big invisible box over the map.
// Clicking anywhere on the map (outside a port) closes the open port widget
UCLASS()
class GAMETEST2D_API ACPP_ClickAbleMapArea : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACPP_ClickAbleMapArea();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// The box that receives the clicks, this is the root component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Map Click")
	UBoxComponent* ClickArea;

	// Runs when the map is clicked, bound in BeginPlay
	// Must be a UFUNCTION so AddDynamic can bind to it
	UFUNCTION()
	void OnMapClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

};
