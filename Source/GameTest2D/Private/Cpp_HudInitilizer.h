//HudInitilizer.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Cpp_HUDInitilizer.generated.h"

class UCpp_PlayerHUDWidget;

UCLASS()
class GAMETEST2D_API ACpp_HUDInitilizer : public AActor
{
	GENERATED_BODY()

public:
	ACpp_HUDInitilizer();
	
	virtual void Tick(float DeltaTime) override;
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HUD")
	TSubclassOf<UCpp_PlayerHUDWidget> PlayerHUDClass;

	UPROPERTY(Transient)
	TObjectPtr<UCpp_PlayerHUDWidget> PlayerHUD;
	
};
