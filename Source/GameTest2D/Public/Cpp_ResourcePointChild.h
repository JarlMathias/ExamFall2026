// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "C_PortBase.h"
#include "Item.h"
#include "TimerManager.h"
#include "Components/TimelineComponent.h"
#include "Cpp_ResourcePointChild.generated.h"

class UResourceWidget;
class USphereComponent;

// A resource spot on the map. It is a port (clickable, has mesh and inventory from AC_PortBase)
// and also gives its resource to whoever overlaps its pickup sphere.
UCLASS()
class GAMETEST2D_API ACpp_ResourcePointChild : public AC_PortBase
{
	GENERATED_BODY()

public:
	ACpp_ResourcePointChild();

	//resource Points Give their free item
	virtual int32 GetItemPrice(const FItem& Item) const override{return 0;}
	
protected:
	virtual void BeginPlay() override;

	//What Item/Resource to give the players Inventory
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	FItem ResourceItem;
	
	// the point gather resources
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource", meta = (ClampMin = "0.1"))
	float GatherInterval = 5.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Resource Spots", meta = (ClampMin = "1"))
	int32 GatherAmount = 1;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Spots", meta = (ClampMin = "1"))
	int32 MaxStorage = 10;
	
	// Boat collecting
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource collecting", meta = (ClampMin = "0.1"))
	float BoatCollectInterval = 1.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource collecting", meta = (ClampMin = "1"))
	int32 BoatCollectAmount = 1;
	
	UFUNCTION()
	void OnGatherFinished();
	
	UFUNCTION()
	void OnCollectFinished();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource collecting")
	FTimerHandle BoatCollectTimer;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource collecting")
	FTimerHandle GatherTimer;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UResourceWidget> ResourceWidgetclass;

	UPROPERTY(Transient)
	TObjectPtr<UResourceWidget> ResourceWidgetInstance = nullptr;
	
	virtual void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed) override;
};