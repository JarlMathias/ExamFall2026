/** @file Monument_Widget.cpp
 * @brief Implementation of UMonument_Widget. */
#include "Monument_Widget.h"
#include "Blueprint/UserWidget.h"
#include "Components/Widget.h"
#include "Input/Reply.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

/** @brief Updates the displayed cost when the owning monument creates the prompt. */
void UMonument_Widget::SetPrice(int32 Price)
{
	if (PriceText)
	{
		PriceText->SetText(FText::FromString(
			FString::Printf(TEXT("Price: %d Gold"), Price)));
	}
}

/** @brief Binds the confirm and close button click events. */
void UMonument_Widget::NativeConstruct()
{
	Super::NativeConstruct();

	// AddUniqueDynamic prevents duplicate bindings if the widget is reconstructed.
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



/** @brief Forwards the confirm click to OnPurchaseConfirmed. */
void UMonument_Widget::HandleConfirmPurchaseClicked()
{
	// The actor validates funds and starts construction in response.
	OnPurchaseConfirmed.Broadcast();
}

/** @brief Forwards the close click to OnCloseRequested. */
void UMonument_Widget::HandleCloseClicked()
{
	// Let the actor remove the prompt and restore game input.
	OnCloseRequested.Broadcast();
}
