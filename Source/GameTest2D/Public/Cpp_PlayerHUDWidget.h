#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Cpp_PlayerHUDWidget.generated.h"

class UButton;
class USpinBox;
class UTextBlock;

UCLASS()
class GAMETEST2D_API UCpp_PlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
	
public:
	virtual void NativeConstruct() override;
	
	UFUNCTION(BluePrintCallable)
	void SetGold(int32 NewGold);
	
	UFUNCTION(BluePrintCallable)
	void SetBoatCount(int32 NewBoatCount);
	
	UFUNCTION(BluePrintCallable)
	void SetBoatSpeed(float NewBoatSpeed);
	
	UFUNCTION(BluePrintCallable)
	void SetCargoLimit(int32 NewCargoLimit);
	
	UFUNCTION(BlueprintCallable)
	void SetTimer(int32 NewTimer);
protected:
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* GoldText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* BoatCountText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* BoatSpeedText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* CargoLimitText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UTextBlock* TimerText;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	USpinBox* SpeedSpinBox;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	USpinBox* SeedSpinBox;
	
	UPROPERTY(meta = (BindWidget),VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UButton* StartSimButton;
	
	UFUNCTION()
	void OnSpeedChanged(float NewValue);
	
	UFUNCTION()
	void OnSeedChanged(float NewValue);
	
	UFUNCTION()
	void OnStartSimClicked();
};
