#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "C_PortBase.h"
#include "InventoryWidget.generated.h"


struct FItem;
class UScrollBox;
class UButton;
class UTextBlock;
class UItemWidget;

UCLASS()
class GAMETEST2D_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION()
	void RefreshInventory();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port / Inventory")
	TObjectPtr<AC_PortBase> Port = nullptr;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> InventoryContainer;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TravelButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NotStormTravelButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WidgetTitle;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory")
	TSubclassOf<UItemWidget> ItemWidgetClass;
	
	FString PortName;
	
	UFUNCTION()
	void OnCloseClicked();
	
	UFUNCTION()
	void OnTravelClicked();
	
	void AddInventorySlot(FItem Item);

public:
	void SetPort(AC_PortBase* InPort);

	void SetPortName(FString InName);
	
	UFUNCTION()
	void OnNotStormTravelClicked();
	
	void Refresh();
};
