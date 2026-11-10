// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Cpp_PlayerHUDWidget.generated.h"

/**
 * 
 */

class UTextBlock;

UCLASS()
class GAMETEST2D_API UCpp_PlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
	
public:
	UFUNCTION(BluePrintCallable)
	void SetGold(int32 NewGold);
	
	UFUNCTION(BluePrintCallable)
	void SetBoatCount(int32 NewBoatCount);
	
	UFUNCTION(BluePrintCallable)
	void SetBoatSpeed(float NewBoatSpeed);
	
	UFUNCTION(BluePrintCallable)
	void SetBoatSpeedText(const FString& NewBoatSpeedText);
	
protected:
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* GoldText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* BoatCountText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* BoatSpeedText;
	
	
	
};
