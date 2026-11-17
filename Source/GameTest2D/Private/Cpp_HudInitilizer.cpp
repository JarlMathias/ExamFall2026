//HudInitilizer.cpp

#include "Cpp_HUDInitilizer.h"

#include "PlayerHud.h"
#include "GameTest2DGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "kismet/GameplayStatics.h"


ACpp_HUDInitilizer::ACpp_HUDInitilizer()
{
	PrimaryActorTick.bCanEverTick = true;
	
}

void ACpp_HUDInitilizer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!PlayerHUD)
	{
		return;
	}
	
	const UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>();
	if (!GameInstance){return;}
	
	
	PlayerHUD->SetGold(GameInstance->Gold);
	PlayerHUD->SetBoatCount(GameInstance->GlobalBoatCapacity);
	PlayerHUD->SetBoatSpeed(GameInstance->GlobalBoatSpeed);
}

void ACpp_HUDInitilizer::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this,0);

	if (!PlayerController || !PlayerController->IsLocalController())
	{
		return;
	}
	
	if (!PlayerHUDClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerHUDClass is not assigned."));
		return;
		
	}
	
	PlayerHUD = CreateWidget<UCpp_PlayerHUDWidget>(
	PlayerController,
	PlayerHUDClass);
	
	if (PlayerHUD)
	{
		PlayerHUD->AddToViewport();
		if (const UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>())
		{
			
			PlayerHUD->SetGold(GameInstance->Gold);
			PlayerHUD->SetBoatCount(GameInstance->GlobalBoatCapacity);
			PlayerHUD->SetBoatSpeed(GameInstance->GlobalBoatSpeed);
		}
	}
}
