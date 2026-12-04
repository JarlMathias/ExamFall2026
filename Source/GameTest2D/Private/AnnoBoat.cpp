#include "AnnoBoat.h"
#include <cmath>
#include "GameTest2DGameInstance.h"
#include "Components/StaticMeshComponent.h"

AnnoBoat::AnnoBoat()
{
	// Tick every frame so the boat can glide between simulation steps
	PrimaryActorTick.bCanEverTick = true;

	// Create root component
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;

	// Create mesh component
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	
	return;
}

void AnnoBoat::Initialize(double startX, double startY, double boatSpeed, UStaticMesh* mesh, double simStepDuration)
{
	x = startX;
	y = startY;
	speed = boatSpeed;
	BoatMesh = mesh;
	StepDuration = FMath::Max(static_cast<float>(simStepDuration), KINDA_SMALL_NUMBER);

	MeshComp->SetStaticMesh(BoatMesh);
	MeshComp->SetRelativeScale3D(MeshComp->GetRelativeScale3D() * 1.5f);

	// Start at the initial position without interpolating
	const FVector startLocation(x * scale, y * scale, 0.0f);
	SetActorLocation(startLocation);
	StartLocation = startLocation;
	TargetLocation = startLocation;
	InterpAlpha = 1.0f;
}

void AnnoBoat::Move(const FLocation& destination, double stepDuration, double boatSpeed)
{
	speed = boatSpeed;
	StepDuration = FMath::Max(static_cast<float>(stepDuration), KINDA_SMALL_NUMBER);

	double dx = destination.x - x;
	double dy = destination.y - y;

	double distance = std::sqrt(dx * dx + dy * dy);

	if (distance == 0)
	{
		return;
	}

	double moveDistance = std::min(speed, distance);

	x += (dx / distance) * moveDistance;
	y += (dy / distance) * moveDistance;

	// Face the direction of travel
	const float travelYaw = FMath::RadiansToDegrees(std::atan2(dy, dx));
	TargetRotation = FRotator(0.0f, travelYaw + MeshYawOffset, 0.0f);

	// Don't snap the actor here. Glide from where the mesh currently is
	// to the new simulation position over one simulation step (see Tick).
	StartLocation = GetActorLocation();
	TargetLocation = FVector(x * scale, y * scale, 0.0f);
	InterpAlpha = 0.0f;
}

void AnnoBoat::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Smoothly turn towards the travel direction (takes the shortest way around)
	const FRotator currentRotation = GetActorRotation();
	if (!currentRotation.Equals(TargetRotation, 0.1f))
	{
		SetActorRotation(FMath::RInterpTo(currentRotation, TargetRotation, DeltaTime, TurnSpeed));
	}

	if (InterpAlpha >= 1.0f)
	{
		return;
	}

	InterpAlpha = FMath::Min(InterpAlpha + DeltaTime / StepDuration, 1.0f);
	SetActorLocation(FMath::Lerp(StartLocation, TargetLocation, InterpAlpha));
}
