// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "C_PortBase.h"
#include "Item.h"
#include "Cpp_ResourcePointChild.generated.h"

class USphereComponent;

// A resource spot on the map. It is a port (clickable, has mesh and inventory from AC_PortBase)
// and also gives its resource to whoever overlaps its pickup sphere.
UCLASS()
class GAMETEST2D_API ACpp_ResourcePointChild : public AC_PortBase
{
	GENERATED_BODY()

public:
	ACpp_ResourcePointChild();

protected:
	virtual void BeginPlay() override;

	// Overlap area used to pick up the resource (mesh and click box come from AC_PortBase)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Spots")
	USphereComponent* SphereComponent;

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
};
