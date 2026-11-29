#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "Blueprint/UserWidget.h"
#include "C_PortBase.h"
#include "ItemWidget.generated.h"

class Aboat_blueprint;
class UButton;
class UTextBlock;

UCLASS()
class GAMETEST2D_API UItemWidget : public UUserWidget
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
	TObjectPtr<UButton> BuyButton;
	
	UFUNCTION()
	void OnBuyButtonClicked();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "References")
	TObjectPtr<AC_PortBase> Port = nullptr;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "References")
	TObjectPtr<Aboat_blueprint> CurrentBoat;
	
	UPROPERTY()
	int32 ItemPrice;
	
public:
	void SetItem(FItem InItem);
	
	void SetPort(AC_PortBase* InPort);
};
