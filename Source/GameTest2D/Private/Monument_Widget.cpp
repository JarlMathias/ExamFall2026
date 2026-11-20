#include "Monument_Widget.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"


void UMonument_Widget::SetPrice(int32 Price)
{
	if (PriceText)
	{
		PriceText->SetText(FText::FromString(
			FString::Printf(TEXT("Price: %d Gold"), Price)));
	}
}

void UMonument_Widget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ConfirmPurchaseButton)
	{
		ConfirmPurchaseButton->OnClicked.AddUniqueDynamic(
			this, &UMonument_Widget::HandleConfirmPurchaseClicked);
	}

	if (CloseButton)
	{
		CloseButton->OnClicked.AddUniqueDynamic(
			this, &UMonument_Widget::HandleCloseClicked);
	}
}

void UMonument_Widget::HandleConfirmPurchaseClicked()
{
	OnPurchaseConfirmed.Broadcast();
}

void UMonument_Widget::HandleCloseClicked()
{
	OnCloseRequested.Broadcast();
}
