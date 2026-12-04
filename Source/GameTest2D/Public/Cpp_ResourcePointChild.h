// Fill out your copyright notice in the Description page of Project Settings.

/** @file Cpp_ResourcePointChild.h
 * @brief Resource point port that generates a resource over time and loads it onto docked boats. */
#pragma once

#include "CoreMinimal.h"
#include "C_PortBase.h"
#include "Item.h"
#include "TimerManager.h"
#include "Components/TimelineComponent.h"
#include "Cpp_ResourcePointChild.generated.h"

class UResourceWidget;
class USphereComponent;

/** @brief A resource spot on the map.
 * It is a port (clickable, has mesh and inventory from AC_PortBase) that periodically gathers
 * its ResourceItem into its own inventory (up to MaxStorage) and periodically transfers it to
 * boats that have arrived at this port. Its items are free (price 0). */
UCLASS()
class GAMETEST2D_API ACpp_ResourcePointChild : public AC_PortBase
{
	GENERATED_BODY()

public:
	/** @brief Default constructor. */
	ACpp_ResourcePointChild();

	/** @brief Resource points give their items away for free.
	 * @param Item Ignored.
	 * @return Always 0. */
	virtual int32 GetItemPrice(const FItem& Item) const override{return 0;}
	
protected:
	/** @brief Limits the inventory to one item type and starts the gather and boat-collect timers. */
	virtual void BeginPlay() override;

	/** Item/resource that this point produces and gives to the player's boats. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	FItem ResourceItem;
	
	/** Seconds between each time the point gathers resources into its own storage. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource", meta = (ClampMin = "0.1"))
	float GatherInterval = 5.f;
	
	/** Amount of the resource gathered each GatherInterval. */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Resource Spots", meta = (ClampMin = "1"))
	int32 GatherAmount = 1;
	
	/** Maximum amount of the resource the point can store. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Spots", meta = (ClampMin = "1"))
	int32 MaxStorage = 10;
	
	/** Seconds between each transfer of resources from the point to docked boats. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource collecting", meta = (ClampMin = "0.1"))
	float BoatCollectInterval = 1.f;
	
	/** Maximum amount transferred to each docked boat per BoatCollectInterval. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource collecting", meta = (ClampMin = "1"))
	int32 BoatCollectAmount = 1;
	
	/** @brief Gather timer callback; adds up to GatherAmount of the resource, limited by MaxStorage. */
	UFUNCTION()
	void OnGatherFinished();
	
	/** @brief Collect timer callback; moves resources to every boat at this port that has reached its destination, limited by the boat's free space. */
	UFUNCTION()
	void OnCollectFinished();
	
	/** Looping timer that drives OnCollectFinished(). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource collecting")
	FTimerHandle BoatCollectTimer;
	
	/** Looping timer that drives OnGatherFinished(). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource collecting")
	FTimerHandle GatherTimer;
	
	/** Widget class opened when the resource point is clicked. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UResourceWidget> ResourceWidgetclass;

	/** Most recently opened resource widget. */
	UPROPERTY(Transient)
	TObjectPtr<UResourceWidget> ResourceWidgetInstance = nullptr;
	
	/** @brief Closes any open port widget and opens a UResourceWidget for this point.
	 * @param TouchedComponent The clicked component.
	 * @param ButtonPressed The mouse button used. */
	virtual void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed) override;
	
	virtual void OnHotKeyClicked() override;
};