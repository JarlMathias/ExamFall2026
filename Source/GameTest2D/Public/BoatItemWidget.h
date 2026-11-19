#pragma once
#include "Item.h"
#include "Blueprint/UserWidget.h"
#include "BoatItemWidget.generated.h"

class UBoatWidget;
class Aboat_blueprint;
class AC_PortBase;
class UButton;
class UTextBlock;

UCLASS()
class GAMETEST2D_API UBoatItemWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY()
	FItem Item;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextPrice;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextDescription;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextAmount;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SellButton;
	
	UFUNCTION()
	void OnSellButtonClicked();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "References")
	TObjectPtr<Aboat_blueprint> Boat = nullptr;
	
	UPROPERTY()
	float ItemPrice;
	
public:
	void SetItem(FItem InItem);
	void SetBoat(Aboat_blueprint* InBoat);
};
