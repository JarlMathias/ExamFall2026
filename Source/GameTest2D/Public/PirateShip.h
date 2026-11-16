// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "vector"
#include "GameFramework/Actor.h"
#include "PirateShip.generated.h"

UCLASS()
class GAMETEST2D_API APirateShip : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APirateShip();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;

	// Static mesh component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	std::vector<std::pair<int, int>> inDirections;
	
	UFUNCTION()
	void boatMove();
	
	UFUNCTION(BlueprintCallable)
	void HandleBoatMove();
	
	int CurrentDirectionIndex = 0;

};
