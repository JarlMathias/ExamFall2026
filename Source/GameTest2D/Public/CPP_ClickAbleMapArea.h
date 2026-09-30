// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "CPP_ClickAbleMapArea.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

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
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Map Click")
	UBoxComponent* ClickArea;

	UFUNCTION()
	void OnMapClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

};
