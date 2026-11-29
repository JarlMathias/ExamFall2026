// Fill out your copyright notice in the Description page of Project Settings.

/** @file PirateShip.h
 * @brief Hostile pirate ship actor that hunts the nearest travelling boat and steals its cargo. */

#pragma once

#include "CoreMinimal.h"
#include "vector"
#include "TimerManager.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "PirateShip.generated.h"

/** @brief A pirate ship that chases boats across the storm-free map.
 *
 * The pirate repeatedly runs A* towards the nearest boat that is still travelling, re-planning every few
 * tiles. When it overlaps a boat it removes all items from the boat's inventory. The pirate destroys itself
 * after deathTime seconds, or immediately if it ends up on an impassable tile. */
UCLASS()
class GAMETEST2D_API APirateShip : public AActor
{
	GENERATED_BODY()
	
public:	
	/** @brief Creates the root, mesh and collision sphere, and binds the overlap handler. */
	APirateShip();

protected:
	/** @brief Called when the game starts or when spawned. */
	virtual void BeginPlay() override;

	/** Timer that destroys the pirate after deathTime seconds. */
	FTimerHandle PirateDeath;
	/** Timer used to retry pathfinding after a short wait. */
	FTimerHandle PirateWait;

public:	
	/** @brief Called every frame.
	 * @param DeltaTime Seconds since the last frame. */
	virtual void Tick(float DeltaTime) override;

	/** Root scene component. */
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;

	/** Visual mesh of the pirate ship (no collision). */
	UPROPERTY(EditAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;

	/** Sphere that overlaps boats (ECC_GameTraceChannel1) to trigger PirateKill. */
	UPROPERTY(EditAnywhere, Category = "Components")
	USphereComponent* CollisionSphere;

	/** @brief Overlap handler: steals all cargo from an overlapping boat.
	 *
	 * Empties the boat's inventory, restarts the death timer and clears all path tiles on the map.
	 * @param OverlappedComponent The pirate's collision sphere.
	 * @param OtherActor The actor that was overlapped (only Aboat_blueprint is handled).
	 * @param OtherComp The other actor's overlapping component.
	 * @param OtherBodyIndex Body index of the other component.
	 * @param bFromSweep Whether the overlap came from a sweep.
	 * @param SweepResult Hit result of the sweep, if any. */
	UFUNCTION()
	void PirateKill(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
	
	/** Current A* path as ordered (x, y) tile coordinates. */
	std::vector<std::pair<int, int>> inDirections;

	/** @brief Moves one tile along the path and re-schedules itself through a latent MoveComponentTo.
	 *
	 * Re-plans with HandleBoatMove after 5 steps or when the end of the path is reached; if it barely
	 * moved (index <= 2) it waits 5 seconds before re-planning. */
	UFUNCTION()
	void boatMove();

	/** @brief Finds the nearest travelling boat and computes an A* path towards it on the storm-free map.
	 *
	 * Destroys the pirate if it is on an impassable tile, and retries after 1 second if the target tile is impassable. */
	UFUNCTION(BlueprintCallable)
	void HandleBoatMove();

	/** Index of the next tile in inDirections to move to. */
	int CurrentDirectionIndex = 0;

	/** @brief Starts hunting and starts the death timer. Call after spawning. */
	UFUNCTION()
	void OnSpawn();

	/** @brief Destroys the pirate ship. */
	UFUNCTION()
	void PirateDeathTimer();

	/** Lifetime in seconds before the pirate is destroyed. */
	float deathTime = 100.f;

	/** Time multiplier per tile used in MoveComponentTo (smaller is faster). */
	float pirateSpeed = 1.f;

	/** @brief Sets ToTurnRot to face from the current path tile towards the next one. */
	void SetPirateRotation();

	/** Target rotation used for the next MoveComponentTo step. */
	FRotator ToTurnRot = {0, 0, 0};
};
