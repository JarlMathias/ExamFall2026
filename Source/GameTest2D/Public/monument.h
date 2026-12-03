// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "monument.generated.h"

class UWinScreenWidget;

UCLASS()
class GAMETEST2D_API Amonument : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	Amonument();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	// The visual of the port, has no collision so it doesn't block the clicks
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditAnywhere, Category = "Port")
	UMaterial* BuildingMaterial;
	
	UPROPERTY(EditAnywhere, Category = "Port")
	UMaterial* CompledMaterial;
	
	UFUNCTION()
	void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
	
	UFUNCTION()
	void startBuildingMonument(int finished);

	// The WBP (child of UWinScreenWidget) shown when the monument is completed
	UPROPERTY(EditAnywhere, Category = "WinScreen")
	TSubclassOf<UWinScreenWidget> WinScreenClass;

private:
	UPROPERTY(Transient)
	TObjectPtr<UWinScreenWidget> WinScreen;

	void ShowWinScreen();

};
