// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Cpp_Monument.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class UWinLoseWidget;

UENUM(BlueprintType)
enum class EMonumentState : uint8
{
	UnBuilt,
	Building,
	Built
};

UCLASS()
class GAMETEST2D_API ACpp_Monument : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACpp_Monument();

	UFUNCTION(BlueprintCallable, Category = "Monument")
	void ShowEndScreen(bool bWon);

	UFUNCTION(BlueprintPure, Category = "Monument")
	float GetBuildProgress() const;

	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	USceneComponent* RootComp;
	
	// Invisible box that receives the mouse clicks, this is the root component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	// The visual of the port, has no collision so it doesn't block the clicks
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UStaticMeshComponent* MonumentMesh;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Monument")
	int32 MonumentPrice = 1000;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UWinLoseWidget> WinLoseWidgetClass;
	
	UPROPERTY(Transient)
	TObjectPtr<UWinLoseWidget> WinLoseWidgetInstance = nullptr;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monument", meta = (ClampMin = "0.1"))
	float BuildTime = 10.0f;
	
	UPROPERTY(BlueprintReadOnly, Category = "Monument")
	EMonumentState MonumentState = EMonumentState::UnBuilt;
	
	FTimerHandle BuildTimerHandle;
	void FinishedBuilding();
	
	UFUNCTION()
	void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
