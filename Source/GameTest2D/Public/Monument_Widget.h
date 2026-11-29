#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Monument_Widget.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMonumentPurchaseConfirmed);

// Displays the monument cost and reports the player's choice to the owning actor.
UCLASS()
class GAMETEST2D_API UMonument_Widget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Monument")
	void SetPrice(int32 Price);

	// These events let the monument actor handle purchase logic and closing the prompt.
	UPROPERTY(BlueprintAssignable, Category = "Monument")
	FMonumentPurchaseConfirmed OnPurchaseConfirmed;

	UPROPERTY(BlueprintAssignable, Category = "Monument")
	FMonumentPurchaseConfirmed OnCloseRequested;

protected:
	// Hooks up the buttons after the widget's bound Blueprint controls are ready.
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PriceText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmPurchaseButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	virtual void NativeDestruct() override;
	
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeMouseCaptureLost(const FPointerEvent& InMouseEvent) override;


private:
	// Button handlers forward UI actions through the public delegates.
	UFUNCTION()
	void HandleConfirmPurchaseClicked();

	UFUNCTION()
	void HandleCloseClicked();
	
	bool bIsDragging = false;
	
	FVector2D DragStartMouse = FVector2D::ZeroVector;
	FVector2D DragStartTranslation = FVector2D::ZeroVector;
};
