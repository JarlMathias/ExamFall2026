// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include  "Item.h"
#include "CPP_ResourcePointsBase.generated.h"

class USphereComponent;
class UStaticMeshComponent;


UCLASS()
class GAMETEST2D_API ACPP_ResourcePointsBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACPP_ResourcePointsBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Spots")
	USphereComponent* SphereComponent;
	
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Spots")
	UStaticMeshComponent* MeshComponent;
	
	//What Item/Resource to give the players Inventory
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	FItem ResourceItem;
	
	//How much you pick up at a time
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	int32 ResourceAmount = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	bool bDestroyAfterPickup = true;
	
	UFUNCTION()
	void OnResourceOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
