// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Maps.h"
#include "GameFramework/Pawn.h"
#include "vector"
#include "TimerManager.h"
#include "boat_blueprint.generated.h"

UCLASS()
class GAMETEST2D_API Aboat_blueprint : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	Aboat_blueprint();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Timer used to trigger the next movement
	FTimerHandle BoatMoveTimer;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;

	// Static mesh component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	//this is what a* returns, and is and array of cordinets in the map, needs to be converted to work
	std::vector<std::pair<int, int>> inDirections;
	
	//Setting the length of the move functions
	//UFUNCTION(BlueprintCallable)
	void boatDirections(int iteration, const std::vector<std::vector<int>>& inGrid, int xGoal, int yGoal);
	
	//Moves the pawn function
	UFUNCTION(BlueprintCallable)
	void boatMove();
	
	UFUNCTION()
	void CheckTileBoatOn(int row, int col);
	
	//Start
	//UPROPERTY(BlueprintReadWrite) cannot use pair if we need to read it in blueprint
	std::pair<int, int> starts {6,6}; // already variable called start so needed to change
	//Goal
	//UPROPERTY(BlueprintReadWrite) cannot use pair if we need to read it in blueprint
	std::pair<int, int> goals {0,0}; // already variable called goal so needed to change
	
	// Needed for the move function
	int CurrentDirectionIndex = 0;

	UPROPERTY(EditAnywhere)
	float boatSpeed = 2.f;
	
	//Debug, delete when finished
	UPROPERTY(EditAnywhere, meta = (ClampMin = "0", ClampMax = "4899"))
	int setInEditiorGoalY = 2900;
	UPROPERTY(EditAnywhere, meta = (ClampMin = "0", ClampMax = "4899"))
	int setInEditiorGoalX = 2900;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
