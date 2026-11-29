#pragma once
#include "Item.h"
#include "Blueprint/UserWidget.h"
#include "ResourceWidget.generated.h"

class UTextBlock;
class UButton;
class AC_PortBase;

UCLASS()
class GAMETEST2D_API UResourceWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION()
	void RefreshInventory();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource Point")
	TObjectPtr<AC_PortBase> ResourcePoint = nullptr;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TravelButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NotStormTravelButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextDescription;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextAmount;
	
	UFUNCTION()
	void OnCloseClicked();
	
	UFUNCTION()
	void OnTravelClicked();
	
	UFUNCTION()
	void OnNotStormTravelClicked();
	
public:
	void SetResourcePoint(AC_PortBase* InPort);
	
	void Refresh();
};
