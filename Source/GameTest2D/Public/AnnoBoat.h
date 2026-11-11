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
	double speed;

public:
	AnnoBoat();
	
	void Initialize(double startX, double startY, double boatSpeed, UStaticMesh* mesh);
	
	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;
	
	// Mesh component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	// Static mesh
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMesh> BoatMesh;
	
	float scale = 10.0f;
	
	void Move(const FLocation& destination);
};
