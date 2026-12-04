#pragma once
#include "AnnoBoat.generated.h"

struct FLocation;

UCLASS()
class GAMETEST2D_API AnnoBoat : public AActor
{
	GENERATED_BODY()
	
protected:
	double x;
	double y;

	// Visual interpolation between simulation steps
	FVector StartLocation = FVector::ZeroVector;   // where the mesh was when the last step happened
	FVector TargetLocation = FVector::ZeroVector;  // where the simulation says the boat is now
	float InterpAlpha = 1.0f;                      // 0 = at StartLocation, 1 = at TargetLocation
	float StepDuration = 1.0f / 15.0f;             // seconds between simulation steps

	// Visual rotation
	FRotator TargetRotation = FRotator::ZeroRotator; // direction the boat should face

public:
	double speed;
	
	AnnoBoat();

	void Initialize(double startX, double startY, double boatSpeed, UStaticMesh* mesh, double simStepDuration = 1.0 / 15.0);

	virtual void Tick(float DeltaTime) override;

	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;
	
	// Mesh component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	// Static mesh
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMesh> BoatMesh;
	
	float scale = 30.0f;

	// How fast the boat turns towards its travel direction (higher = snappier)
	UPROPERTY(EditAnywhere, Category = "Movement")
	float TurnSpeed = 10.0f;

	// Extra yaw added if the mesh's front doesn't point along +X (e.g. 90 or -90)
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MeshYawOffset = 90.0f;
	
	// stepDuration = current seconds between simulation steps (GameInstance dt), so the
	// glide always lasts exactly one step, even when the player changes game speed.
	void Move(const FLocation& destination, double stepDuration, double boatSpeed);
};
