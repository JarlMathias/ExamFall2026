// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "vector"
#include "TimerManager.h"
#include "Components/SphereComponent.h"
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
	
	FTimerHandle PirateDeath;
	FTimerHandle PirateWait;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;

	// Static mesh component
	UPROPERTY(EditAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	UPROPERTY(EditAnywhere, Category = "Components")
	USphereComponent* CollisionSphere;
	
	UFUNCTION()
	void PirateKill(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
	
	std::vector<std::pair<int, int>> inDirections;
	
	UFUNCTION()
	void boatMove();
	
	UFUNCTION(BlueprintCallable)
	void HandleBoatMove();
	
	int CurrentDirectionIndex = 0;
	
	UFUNCTION()
	void OnSpawn();
	
	UFUNCTION()
	void PirateDeathTimer();
	
	float deathTime = 100.f;
	
	float pirateSpeed = 1.f;
	
	void SetPirateRotation();
	
	FRotator ToTurnRot = {0, 0, 0};
};
