//PlayerHuD.cpp
// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerHud.h"
#include "Components/TextBlock.h"



void UCpp_PlayerHUDWidget::SetGold(int32 NewGold)
{
	if (GoldText)
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %d"), NewGold)));
	}
}



void UCpp_PlayerHUDWidget::SetBoatCount(int32 NewBoatCount)
{
	if (BoatCountText)
	{
		BoatCountText->SetText(FText::FromString(FString::Printf(TEXT("Boat Count: %d"), NewBoatCount)));
	}
}

void UCpp_PlayerHUDWidget::SetBoatSpeed(float NewBoatSpeed)
{
	if (BoatSpeedText)
	{
		BoatSpeedText->SetText(FText::FromString(FString::Printf(TEXT("Boat Speed: %.1f"), NewBoatSpeed)));
	}
}

void UCpp_PlayerHUDWidget::SetBoatSpeedText(const FString& NewBoatSpeedText)
{
	if (BoatSpeedText)
	{
		BoatSpeedText->SetText(FText::FromString(NewBoatSpeedText));
	}
}
