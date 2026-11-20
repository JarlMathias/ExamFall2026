#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Monument_Widget.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMonumentPurchaseConfirmed);

UCLASS()
class GAMETEST2D_API UMonument_Widget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Monument")
	void SetPrice(int32 Price);

	UPROPERTY(BlueprintAssignable, Category = "Monument")
	FMonumentPurchaseConfirmed OnPurchaseConfirmed;

	UPROPERTY(BlueprintAssignable, Category = "Monument")
	FMonumentPurchaseConfirmed OnCloseRequested;

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PriceText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmPurchaseButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;

private:
	UFUNCTION()
	void HandleConfirmPurchaseClicked();

	UFUNCTION()
	void HandleCloseClicked();
};
