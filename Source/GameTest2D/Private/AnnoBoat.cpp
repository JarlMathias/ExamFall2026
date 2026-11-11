#include "AnnoBoat.h"
#include <cmath>
#include "GameTest2DGameInstance.h"
#include "Components/StaticMeshComponent.h"

AnnoBoat::AnnoBoat()
{
	// Create root component
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	// Create mesh component
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	
	return;
}

void AnnoBoat::Initialize(double startX, double startY, double boatSpeed, UStaticMesh* mesh)
{
	x = startX;
	y = startY;
	speed = boatSpeed;
	BoatMesh = mesh;

	MeshComp->SetStaticMesh(BoatMesh);
}

void AnnoBoat::Move(const FLocation& destination)
{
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
	
	FVector unrealPosition(
		x * scale,
		y * scale,
		0.0f
	);
	
	SetActorLocation(unrealPosition);
}
