#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Maps.h"
#include "vector"
#include "AnnoBoat.h"
#include "Tickable.h"
#include "mini_anno/simulation_stepper.h"
#include <chrono> 
#include "GameTest2DGameInstance.generated.h"

class USkillTree;
class UWinScreenWidget;

UENUM(BlueprintType)
enum class EMiniAnnoBoatPhase : uint8
{
	NoBoat, InHarbour, SailingOut, Harvesting, SailingToMarket, Selling
};

USTRUCT(BlueprintType)
struct FMiniAnnoBoat
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) EMiniAnnoBoatPhase Phase = EMiniAnnoBoatPhase::NoBoat;
	UPROPERTY(BlueprintReadOnly) double LegProgress = 0.0;      // 0..1 along the current leg
	UPROPERTY(BlueprintReadOnly) double LegDistance = 0.0;
	UPROPERTY(BlueprintReadOnly) double DistanceAlongLeg = 0.0;
	UPROPERTY(BlueprintReadOnly) double Resource = 0.0;         // 0 none, 1 tuna, 2 pearls, 3 driftwood
	UPROPERTY(BlueprintReadOnly) double Harbour = 0.0;          // 0 home, 1-3
	UPROPERTY(BlueprintReadOnly) double Cargo = 0.0;
	UPROPERTY(BlueprintReadOnly) double Health = 0.0;           // 0 = empty slot / sunk
	UPROPERTY(BlueprintReadOnly) double Harvest = 0.0;
	UPROPERTY(BlueprintReadOnly) double Sale = 0.0;
};

USTRUCT(BlueprintType)
struct FMiniAnnoSnapshot
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) int32 StepIndex = 0;
	UPROPERTY(BlueprintReadOnly) double Time = 0.0;
	UPROPERTY(BlueprintReadOnly) bool bFinished = false;
	UPROPERTY(BlueprintReadOnly) double GameResult = 0.0;       // 1 win, -1 loss, 0 playing
	UPROPERTY(BlueprintReadOnly) double Gold = 0.0;
	UPROPERTY(BlueprintReadOnly) double TradeIncome = 0.0;
	UPROPERTY(BlueprintReadOnly) double FleetSize = 0.0;
	UPROPERTY(BlueprintReadOnly) double BoatPrice = 0.0;
	UPROPERTY(BlueprintReadOnly) double BoatSpeed = 0.0;
	UPROPERTY(BlueprintReadOnly) double CargoLimit = 0.0;	
	UPROPERTY(BlueprintReadOnly) double PurchaseOrder = 0.0;    // 0 none, 1-4 boat, 5 speed, 6 capacity
	UPROPERTY(BlueprintReadOnly) double FeaturedHarbour = 0.0;
	UPROPERTY(BlueprintReadOnly) double StormHarbour = 0.0;
	UPROPERTY(BlueprintReadOnly) double PirateAttack = 0.0;
	UPROPERTY(BlueprintReadOnly) double MonumentCompleted = 0.0;
	UPROPERTY(BlueprintReadOnly) double eventHarbour = 0.0;
	UPROPERTY(BlueprintReadOnly) TArray<FMiniAnnoBoat> Boats;   // 4 slots
};

USTRUCT()
struct FLocation
{
	GENERATED_BODY()
	double x;
	double y;
};

UCLASS()
class GAMETEST2D_API UGameTest2DGameInstance : public UGameInstance, public FTickableGameObject
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	UPROPERTY()
	TObjectPtr<USkillTree> SkillTree;
	
	// Stores the current sell-price multiplier for each item.
	UPROPERTY(BlueprintReadWrite, Category = "Economy")
	TMap<FName, float> SellPriceMultipliers;

	// Increase an item's sell price by a percentage.
	UFUNCTION(BlueprintCallable, Category = "Economy")
	void IncreaseSellPrice(FName ItemID, float Percentage);

	// Get the current multiplier for an item.
	UFUNCTION(BlueprintPure, Category = "Economy")
	float GetSellPriceMultiplier(FName ItemID) const;
	
	// Current map
	std::vector<std::vector<int>> Map;
	
	// Global gold
	int32 Gold;
	
	float GlobalBoatSpeed = 1.0f;
	
	int32 GlobalBoatCapacity = 10;
	
	UPROPERTY()
	TArray<TObjectPtr<AnnoBoat>> AnnoBoats;

	FLocation Home{0, 0};
	FLocation Harbour1{1, 0};
	FLocation Harbour2{30, -28.9};
	FLocation Harbour3{64.8, -0.3};
	FLocation Resource1{23.9, 2.5};
	FLocation Resource2{29.9, -2.9};
	FLocation Resource3{35.9, 2.6};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMesh> BoatMesh;

	// ---- Mini Anno simulation ----
	UPROPERTY()
	int32 Scenario = 2;

	UPROPERTY()
	int32 Seed = 1;
	
	/** Creates a fresh simulation at t = 0. Optional: RunSimStep creates one (scenario 2, seed 1) if none exists. */
	UFUNCTION(BlueprintCallable, Category = "MiniAnno")
	void ResetSim();

	/** Runs ONE simulation step (one simulated second). False once the run has finished (t = 900). */
	UFUNCTION(BlueprintCallable, Category = "MiniAnno")
	bool RunSimStep(FMiniAnnoSnapshot& OutSnapshot);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniAnno")
	bool showDebug = false;

	UFUNCTION(BlueprintPure, Category = "MiniAnno")
	bool IsSimFinished() const;

	/** When true, Tick does not advance the simulation (e.g. while the win screen is up). */
	UPROPERTY(BlueprintReadWrite, Category = "MiniAnno")
	bool bSimPaused = true;

	/** Resets the simulation and all Unreal-side state, then reloads the current level. */
	UFUNCTION(BlueprintCallable, Category = "MiniAnno")
	void RestartGame();

	/** WBP (child of UWinScreenWidget) shown when the time runs out (game lost). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MiniAnno")
	TSubclassOf<UWinScreenWidget> LoseScreenClass;

	/** Output of the most recent step, readable from any Blueprint via the game instance. */
	UPROPERTY(BlueprintReadOnly, Category = "MiniAnno")
	FMiniAnnoSnapshot LastSnapshot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniAnno")
	bool bSimDebugPrint = true;

	/** C++ access to the raw output. */
	const mini_anno::StepSnapshot& GetSimSnapshot() const { return SimSnapshot; }
	
	// Clock Stuff
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniAnno")
	TSubclassOf<AActor> stormActor;
	
	UPROPERTY(EditAnywhere, Category = "MiniAnno")
	FVector LocationForStorms;
	
	UPROPERTY()
	AActor* Storm = nullptr;
	
	bool pirateActive = false;
	
	bool stormSpawned = false;
	
	//Clock stuff
	void SetDT(double newSpeed);
	
	double accumulated_time = 0.0;
	double dt = 1.0 / 15;
private:
	TUniquePtr<mini_anno::SteppedSimulation> Sim;
	mini_anno::StepSnapshot SimSnapshot;
	void PrintSimSnapshot() const;

	UPROPERTY(Transient)
	TObjectPtr<UWinScreenWidget> LoseScreen;

	void ShowLoseScreen();
	

	using Clock = std::chrono::steady_clock;
	Clock::time_point currentTime = Clock::now();
};

