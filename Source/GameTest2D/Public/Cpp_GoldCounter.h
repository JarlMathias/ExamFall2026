// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Cpp_GoldCounter.generated.h"

/**
 * 
 */

class UTextBlock;

UCLASS()
class GAMETEST2D_API UCpp_GoldCounter : public UUserWidget
{
	GENERATED_BODY()
	
	protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
		TObjectPtr<UTextBlock> GoldText;
	
	private:
	void RefreshGold(bool bForce);
	
	int32 LastGold = INT32_MIN;
	
};
