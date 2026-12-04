#include "GameTest2DGameInstance.h"
#include <chrono>
#include "Kismet/GameplayStatics.h"
#include "monument.h"
#include "SkillTree.h"
#include "boat_blueprint.h"
#include "Engine/Engine.h"
#include "WinScreenWidget.h"
#include "Engine/GameEngine.h"

void UGameTest2DGameInstance::Init()
{
	Super::Init();
	
	Map = Maps().inCSV("Mapcsv2.csv");
	
	SkillTree = NewObject<USkillTree>(this);

	SkillTree->BuildTree(this);
}

namespace
{
	FMiniAnnoSnapshot ToBlueprint(const mini_anno::StepSnapshot& S)
	{
		FMiniAnnoSnapshot Out;
		Out.StepIndex = (int32)S.stepIndex;
		Out.Time = S.time;
		Out.bFinished = S.finished;
		Out.GameResult = S.gameResult;
		Out.Gold = S.gold;
		Out.TradeIncome = S.tradeIncome;
		Out.FleetSize = S.fleetSize;
		Out.BoatPrice = S.boatPrice;
		Out.BoatSpeed = S.boatSpeed;
		Out.CargoLimit = S.cargoLimit;
		Out.PurchaseOrder = S.purchaseOrder;
		Out.FeaturedHarbour = S.featuredHarbour;
		Out.StormHarbour = S.stormHarbour;
		Out.PirateAttack = S.pirateAttack;
		Out.MonumentCompleted = S.monumentCompleted;
		Out.eventHarbour = S.eventHarbour;
		for (const mini_anno::BoatSnapshot& B : S.boats)
		{
			FMiniAnnoBoat Boat;
			Boat.Phase = static_cast<EMiniAnnoBoatPhase>(static_cast<int>(B.phase));
			Boat.LegProgress = B.legProgress;
			Boat.LegDistance = B.legDistance;
			Boat.DistanceAlongLeg = B.distanceAlongLeg;
			Boat.Resource = B.resource;
			Boat.Harbour = B.harbour;
			Boat.Cargo = B.cargo;
			Boat.Health = B.health;
			Boat.Harvest = B.harvest;
			Boat.Sale = B.sale;
			Out.Boats.Add(Boat);
		}
		return Out;
	}
}

void UGameTest2DGameInstance::ResetSim()
{
	Sim = MakeUnique<mini_anno::SteppedSimulation>(
		mini_anno::ModelParameters::forScenario(Scenario, Seed),
		mini_anno::SimulationSettings{});
	SimSnapshot = mini_anno::StepSnapshot{};
	LastSnapshot = FMiniAnnoSnapshot{};
}

bool UGameTest2DGameInstance::RunSimStep(FMiniAnnoSnapshot& OutSnapshot)
{
	if (!Sim)
	{
		ResetSim();
	}
	if (Sim->finished())
	{
		OutSnapshot = LastSnapshot;
		return false;
	}
	SimSnapshot = Sim->step();
	LastSnapshot = ToBlueprint(SimSnapshot);
	OutSnapshot = LastSnapshot;

	// Game Result is -1 once the time limit is reached without a finished monument
	if (SimSnapshot.gameResult < 0.0)
	{
		ShowLoseScreen();
	}
	if (bSimDebugPrint)
	{
		PrintSimSnapshot();
	}
	
	
	// Creates new unreal boats when new boats are added in simulation
	if (OutSnapshot.Boats.Num() > AnnoBoats.Num())
	{
		for (int i = 0; i < (OutSnapshot.Boats.Num() - AnnoBoats.Num()); i++)
		{
			FActorSpawnParameters SpawnParams;

			AnnoBoat* NewBoat = GetWorld()->SpawnActor<AnnoBoat>(
				AnnoBoat::StaticClass(),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				SpawnParams
			);

			if (NewBoat)
			{
				NewBoat->Initialize(0, 0, OutSnapshot.BoatSpeed, BoatMesh, dt);
				AnnoBoats.Add(NewBoat);
			}
		}
	}
	
	// Move unreal boats
	int index = 0;
	
	for (AnnoBoat* boat : AnnoBoats)
	{
		if (!boat) continue;

		if (OutSnapshot.Boats[index].Phase == EMiniAnnoBoatPhase::SailingOut)
		{
			switch (static_cast<int>(OutSnapshot.Boats[index].Resource))
			{
			case 1:
				boat->Move(Resource1, dt, OutSnapshot.BoatSpeed);
				break;
			case 2:
				boat->Move(Resource2, dt, OutSnapshot.BoatSpeed);
				break;
			case 3:
				boat->Move(Resource3, dt, OutSnapshot.BoatSpeed);
				break;
			default:
				break;
			}
		}

		else if (OutSnapshot.Boats[index].Phase == EMiniAnnoBoatPhase::SailingToMarket)
		{
			switch (static_cast<int>(OutSnapshot.Boats[index].Harbour))
			{
			case 1:
				boat->Move(Harbour1, dt, OutSnapshot.BoatSpeed);
				break;
			case 2:
				boat->Move(Harbour2, dt, OutSnapshot.BoatSpeed);
				break;
			case 3:
				boat->Move(Harbour3, dt, OutSnapshot.BoatSpeed);
				break;
			default:
				break;
			}
		}

		index++;
	}
	
	if (SimSnapshot.monumentInConstruction>0)
	{
		AActor* FoundMonument = UGameplayStatics::GetActorOfClass(
		GetWorld(),
		Amonument::StaticClass()
	);
		if (Amonument* monument = Cast<Amonument>(FoundMonument))
		{
			monument->startBuildingMonument(0);
		}
	}
	
	if (SimSnapshot.monumentCompleted>0)
	{
		AActor* FoundMonument = UGameplayStatics::GetActorOfClass(
			GetWorld(),
			Amonument::StaticClass()
		);
		if (FoundMonument)
		{
			Amonument* monument = Cast<Amonument>(FoundMonument);
			monument->startBuildingMonument(1);
		}
	}
	
	if (SimSnapshot.stormHarbour > 0 || stormSpawned)
	{
		if (SimSnapshot.stormHarbour == 1){LocationForStorms = {0, 30, 200};}
		if (SimSnapshot.stormHarbour == 2){LocationForStorms = {900, -867, 200};}
		if (SimSnapshot.stormHarbour == 3){LocationForStorms = {1944, -9, 200};}
		if (!stormSpawned)
		{
			Storm = GetWorld()->SpawnActor<AActor>(
				stormActor,
				LocationForStorms,
				FRotator::ZeroRotator
			);

			if (Storm)
			{
				stormSpawned = true;
			}
		}

		if (SimSnapshot.stormHarbour == 0 && stormSpawned)
		{
			if (Storm)
			{
				Storm->Destroy();
				Storm = nullptr;
			}

			stormSpawned = false;
		}
		
		if (SimSnapshot.pirateAttack == 1)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				10.f,
				FColor::Yellow,
				"PirateRun"
			);
			
			TArray<AActor*> Boats;

			UGameplayStatics::GetAllActorsOfClass(
				GetWorld(),
				Aboat_blueprint::StaticClass(),
				Boats
			);
			for (AActor* Actor : Boats)
			{
				Aboat_blueprint* Boat = Cast<Aboat_blueprint>(Actor);
				if (Boat)
				{
					if (Boat->boatID == SimSnapshot.eventHarbour)
					{
						Boat->MeshComp->SetHiddenInGame(false);
						pirateActive = true;
					}
				}
			}
		}
		if (SimSnapshot.pirateAttack == 0 && pirateActive)
		{
			TArray<AActor*> Boats;

			UGameplayStatics::GetAllActorsOfClass(
				GetWorld(),
				Aboat_blueprint::StaticClass(),
				Boats
			);
			
			for (AActor* Actor : Boats)
			{
				Aboat_blueprint* Boat = Cast<Aboat_blueprint>(Actor);
				
				if (Boat)
				{
					Boat->MeshComp->SetHiddenInGame(true);
				}
			}
			pirateActive = false;
		}
	}
	
	
	
	return true;
}

void UGameTest2DGameInstance::RestartGame()
{
	// Fresh simulation (gold, fleet, time, monument... all back to start)
	ResetSim();

	// The level reload destroys the actors, so just drop our references to them
	AnnoBoats.Empty();
	Storm = nullptr;
	stormSpawned = false;

	accumulated_time = 0.0;
	currentTime = Clock::now();
	bSimPaused = false;
	LoseScreen = nullptr;

	// The win/lose screen switched to UI-only input. Input mode lives on the viewport and
	// survives OpenLevel, so without this the new level ignores game input (camera zoom/pan etc.)
	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		PlayerController->SetInputMode(InputMode);
	}

	// Reload the current level so the monument, HUD, boats etc. start clean
	const FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}

void UGameTest2DGameInstance::ShowLoseScreen()
{
	// Only show it once
	if (LoseScreen)
	{
		return;
	}

	if (!LoseScreenClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInstance: LoseScreenClass is not assigned."));
		return;
	}

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController)
	{
		return;
	}

	LoseScreen = CreateWidget<UWinScreenWidget>(PlayerController, LoseScreenClass);
	if (!LoseScreen)
	{
		return;
	}

	LoseScreen->AddToViewport(100);

	// Stop the simulation behind the lose screen
	bSimPaused = true;

	// Let the mouse click the buttons
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(LoseScreen->TakeWidget());
	PlayerController->SetInputMode(InputMode);
	PlayerController->bShowMouseCursor = true;
}

bool UGameTest2DGameInstance::IsSimFinished() const
{
	return Sim && Sim->finished();
}

void UGameTest2DGameInstance::SetDT(double newSpeed)
{
	dt = 1.0 / newSpeed;
}

void UGameTest2DGameInstance::PrintSimSnapshot() const
{
	if (!showDebug || !GEngine) return;
	const mini_anno::StepSnapshot& S = SimSnapshot;
	constexpr int32 Key = 91000;   // fixed keys, so each line is overwritten instead of stacking
	constexpr float Show = 20.f;

	auto Line = [&](int32 Index, const FColor& Color, const FString& Text)
	{
		GEngine->AddOnScreenDebugMessage(Key + Index, Show, Color, Text);
	};
	auto Phase = [](mini_anno::BoatPhase P) -> const TCHAR*
	{
		switch (P)
		{
		case mini_anno::BoatPhase::InHarbour:       return TEXT("in harbour");
		case mini_anno::BoatPhase::SailingOut:      return TEXT("sailing out");
		case mini_anno::BoatPhase::Harvesting:      return TEXT("harvesting");
		case mini_anno::BoatPhase::SailingToMarket: return TEXT("to market");
		case mini_anno::BoatPhase::Selling:         return TEXT("selling");
		default:                                    return TEXT("no boat");
		}
	};

	const TCHAR* Result = S.gameResult > 0.0 ? TEXT("WIN") : (S.gameResult < 0.0 ? TEXT("LOSS") : TEXT("playing"));
	Line(0, FColor::Yellow, FString::Printf(TEXT("[MiniAnno] step %d  t=%.0fs  %s"),
		(int32)S.stepIndex, S.time, Result));
	Line(1, FColor::Green, FString::Printf(TEXT("Gold %.1f (%+.1f/s)  fleet %.0f  boat price %.0f  speed %.2f  cargo limit %.0f"),
		S.gold, S.tradeIncome, S.fleetSize, S.boatPrice, S.boatSpeed, S.cargoLimit));
	Line(2, FColor::Green, FString::Printf(TEXT("Upgrades speed %.0f cap %.0f | sold %.0f/%.0f/%.0f | monument %.2f done %.0f"),
		S.speedLevel, S.capacityLevel, S.soldAtHarbour[0], S.soldAtHarbour[1], S.soldAtHarbour[2],
		S.monumentInConstruction, S.monumentCompleted));
	Line(3, FColor::Orange, FString::Printf(TEXT("Featured harbour %.0f | storm at %.0f | pirates %s"),
		S.featuredHarbour, S.stormHarbour, S.pirateAttack > 0.0 ? TEXT("ATTACK") : TEXT("-")));

	for (int32 i = 0; i < (int32)S.boats.size(); ++i)
	{
		const mini_anno::BoatSnapshot& B = S.boats[i];
		Line(4 + i, B.phase == mini_anno::BoatPhase::NoBoat ? FColor(120, 120, 120) : FColor::Cyan,
			FString::Printf(TEXT("Boat %d: %s | res %.0f | harbour %.0f | leg %.0f%% (%.1f/%.0f) | cargo %.2f | hp %.0f"),
				i + 1, Phase(B.phase), B.resource, B.harbour,
				B.legProgress * 100.0, B.distanceAlongLeg, B.legDistance, B.cargo, B.health));
	}
	
}

void UGameTest2DGameInstance::Tick(float DeltaTime)
{
	auto newTime = Clock::now();

	double frameTime =
		std::chrono::duration<double>(newTime - currentTime).count();

	if (frameTime > 0.25)
		frameTime = 0.25;

	currentTime = newTime;

	if (bSimPaused)
	{
		return;
	}

	accumulated_time += frameTime;

	while (accumulated_time >= dt)
	{
		RunSimStep(LastSnapshot);
		accumulated_time -= dt;
	}
}

//For tick
TStatId UGameTest2DGameInstance::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(
		UGameTest2DGameInstance,
		STATGROUP_Tickables
	);
}

// For tick
bool UGameTest2DGameInstance::IsTickable() const
{
	return !IsTemplate();
}



void UGameTest2DGameInstance::IncreaseSellPrice(FName ItemID, float Percentage)
{
	// Create initial multiplier at 100% if it does not exist already
    	float& Multiplier = SellPriceMultipliers.FindOrAdd(ItemID, 1.0f);
    	
    	// Convert percentage to multiplier
    	Multiplier *= 1.0f + (Percentage / 100.0f);
}

float UGameTest2DGameInstance::GetSellPriceMultiplier(FName ItemID) const
{
	const float* Multiplier = SellPriceMultipliers.Find(ItemID);
    	
    	// Return 1.0 if item has never been modified.
    	if (Multiplier == nullptr)
    	{
    		return 1.0f;
    	}
    	
    	return *Multiplier;
}
