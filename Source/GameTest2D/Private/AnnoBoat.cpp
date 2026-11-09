#include "AnnoBoat.h"
#include <cmath>

AnnoBoat::AnnoBoat()
{
	return;
}

void AnnoBoat::Move(const FHarbour& destination)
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
