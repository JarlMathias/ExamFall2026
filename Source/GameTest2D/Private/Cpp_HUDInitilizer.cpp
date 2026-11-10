#include "Cpp_HUDInitilizer.h"

#include "Cpp_PlayerHUDWidget.h"
#include "Inventory.h"
#include "Blueprint/UserWidget.h"
#include "kismet/GameplayStatics.h"


ACpp_HUDInitilizer::ACpp_HUDInitilizer()
{
	PrimaryActorTick.bCanEverTick = false;
	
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
		
		PlayerHUD->SetGold(0);
		PlayerHUD->SetBoatCount(0);
		PlayerHUD->SetBoatSpeed(0);
	}
	

	
	
}
