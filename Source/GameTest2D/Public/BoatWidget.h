#pragma once
#include "Blueprint/UserWidget.h"
#include "BoatWidget.generated.h"

struct FItem;
class UBoatItemWidget;
class UScrollBox;
class UTextBlock;
class UButton;
class Aboat_blueprint;

UCLASS()
class GAMETEST2D_API UBoatWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION()
	void RefreshInventory();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<Aboat_blueprint> Boat = nullptr;
	
	FString BoatName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WidgetTitle;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> InventoryContainer;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UBoatItemWidget> BoatItemWidgetClass;
	
	UFUNCTION()
	void OnCloseClicked();
	
	void AddInventorySlot(FItem Item);
	
public:
	void SetBoat(Aboat_blueprint* InBoat);
	void SetBoatName(FString InBoatName);
	void Refresh();
};
