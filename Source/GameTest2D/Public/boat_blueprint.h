// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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
	
	//Start
	//UPROPERTY(BlueprintReadWrite) cannot use pair if we need to read it in blueprint
	std::pair<int, int> starts {0,0}; // already variable called start so needed to change
	//Goal
	//UPROPERTY(BlueprintReadWrite) cannot use pair if we need to read it in blueprint
	std::pair<int, int> goals {6,6}; // already variable called goal so needed to change
	
	//this is what a* returns, and is and array of cordinets in the map, needs to be converted to work
	std::vector<std::pair<int, int>> inDirections;
	
	//Setting the length of the move functions
	UFUNCTION(BlueprintCallable)
	void boatDirections(int iteration);
	
	//Moves the pawn function
	UFUNCTION(BlueprintCallable)
	void boatMove();
	
	//A*
	//UFUNCTION(BlueprintCallable) cannot use pair if we need to read it in blueprint
	std::vector<std::pair<int, int>> aStar
	(
		const std::vector<std::vector<int>>& grid,
		std::pair<int, int> start,
		std::pair<int, int> goal
	); 
	
	struct Node
	{
		int x, y;
		double g, h; // g = cost from start, h = heuristic
		Node* parent;
		
		double f() const { return g + h; }
	};
	
	struct CompareNode 
	{
		bool operator()(const Node* a, const Node* b) const 
		{
			return a->f() > b->f();
		}
	};
	
	int CurrentDirectionIndex = 0;
	
	double heuristic(int x1, int y1, int x2, int y2);

	bool inBounds(int x, int y, int rows, int cols);

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
