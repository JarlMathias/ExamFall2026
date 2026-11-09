#pragma once
#include "AnnoBoat.generated.h"

// change with actual harbour class when implemented (if implemented)
USTRUCT()
struct FHarbour
{
	GENERATED_BODY()
	double x;
	double y;
};

UCLASS()
class GAMETEST2D_API AnnoBoat : public AActor
{
	GENERATED_BODY()
	
protected:
	double x;
	double y;
	double speed;
	
public:
	AnnoBoat();
	
	float scale = 100.0f;
	
	AnnoBoat(double startX, double startY, double boatSpeed) : x(startX), y(startY), speed(boatSpeed) {}
	
	void Move(const FHarbour& destination);
};
