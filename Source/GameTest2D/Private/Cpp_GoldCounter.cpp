// Fill out your copyright notice in the Description page of Project Settings.


/** @file Cpp_GoldCounter.cpp
 * @brief Implementation of UCpp_GoldCounter. */
#include "Cpp_GoldCounter.h"

#include "GameTest2DGameInstance.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

/** @brief Displays the initial gold amount. */
void UCpp_GoldCounter::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshGold(true);
}

/** @brief Polls the gold amount each frame. */
void UCpp_GoldCounter::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	RefreshGold(false);
}

/** @brief Updates the gold text when forced or when the value changed. */
void UCpp_GoldCounter::RefreshGold(bool bForce)
{
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(UGameplayStatics::GetGameInstance(this));
	if (!GI || !GoldText) return;

	if (!bForce && GI->Gold == LastGold) return; 	
	
	LastGold = GI->Gold;
	GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %d"), LastGold)));
	
}
