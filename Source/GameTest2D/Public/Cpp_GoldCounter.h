// Fill out your copyright notice in the Description page of Project Settings.

/** @file Cpp_GoldCounter.h
 * @brief HUD widget that displays the player's current gold. */
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Cpp_GoldCounter.generated.h"


class UTextBlock;

/** @brief HUD widget showing the gold stored in UGameTest2DGameInstance.
 * Checks the gold every tick and only updates the text when the value has changed. */
UCLASS()
class GAMETEST2D_API UCpp_GoldCounter : public UUserWidget
{
	GENERATED_BODY()
	
	protected:
	/** @brief Forces an initial update of the gold text. */
	virtual void NativeConstruct() override;
	/** @brief Updates the gold text if the gold amount has changed since last tick. */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Text block that displays "Gold: N". */
	UPROPERTY(meta = (BindWidget))
		TObjectPtr<UTextBlock> GoldText;
	
	private:
	/** @brief Reads gold from the game instance and updates GoldText.
	 * @param bForce If true, update the text even if the gold amount is unchanged. */
	void RefreshGold(bool bForce);
	
	/** Last gold value written to GoldText; INT32_MIN means not yet displayed. */
	int32 LastGold = INT32_MIN;
	
};
