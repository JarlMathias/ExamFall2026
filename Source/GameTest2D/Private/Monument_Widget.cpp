#include "Monument_Widget.h"
#include "Blueprint/UserWidget.h"
#include "Components/Widget.h"
#include "Input/Reply.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

// Updates the displayed cost when the owning monument creates the prompt.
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

void UMonument_Widget::NativeDestruct()
{
	Super::NativeDestruct();
}

FReply UMonument_Widget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bool bOnHandle = true;
		if (bOnHandle)
		{
			bIsDragging = true;
			DragStartMouse = InMouseEvent.GetScreenSpacePosition();
			DragStartTranslation = GetRenderTransform().Translation;
			
			return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
		}
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UMonument_Widget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

FReply UMonument_Widget::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

void UMonument_Widget::NativeMouseCaptureLost(const FPointerEvent& InMouseEvent)
{
}

void UMonument_Widget::HandleConfirmPurchaseClicked()
{
	// The actor validates funds and starts construction in response.
	OnPurchaseConfirmed.Broadcast();
}

void UMonument_Widget::HandleCloseClicked()
{
	// Let the actor remove the prompt and restore game input.
	OnCloseRequested.Broadcast();
}
