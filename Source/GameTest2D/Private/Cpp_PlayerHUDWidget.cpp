// Fill out your copyright notice in the Description page of Project Settings.


#include "Cpp_PlayerHUDWidget.h"
#include "Components/TextBlock.h"

void UPlayerHUDWidget::SetGold(int32 Gold)
{
	if (GoldText)
	{
		GoldText->SetText(FText::FromString(FString::FromInt(Gold)));
	}
}
