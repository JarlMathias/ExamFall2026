#include "Cpp_HUDInitilizer.h"

#include "Cpp_PlayerHUDWidget.h"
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
	
	const FMiniAnnoSnapshot& Snapshot = GameInstance->LastSnapshot;
	
	PlayerHUD->SetGold(static_cast<int32>(Snapshot.Gold));
	PlayerHUD->SetBoatCount(static_cast<int32>(Snapshot.FleetSize));
	PlayerHUD->SetBoatSpeed(static_cast<float>(Snapshot.BoatSpeed));
	PlayerHUD->SetTimer(static_cast<int32>(Snapshot.Time));
	PlayerHUD->SetCargoLimit(static_cast<int32>(Snapshot.CargoLimit));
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
			
			PlayerHUD->SetGold(static_cast<int32>(GameInstance->LastSnapshot.Gold));
			PlayerHUD->SetBoatCount(static_cast<int32>(GameInstance->LastSnapshot.FleetSize));
			PlayerHUD->SetBoatSpeed(static_cast<float>(GameInstance->LastSnapshot.BoatSpeed));
			PlayerHUD->SetTimer(static_cast<int32>(GameInstance->LastSnapshot.Time));
			PlayerHUD->SetCargoLimit(static_cast<int32>(GameInstance->LastSnapshot.CargoLimit));
		}
	}
}
