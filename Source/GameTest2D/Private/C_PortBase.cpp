#include "C_PortBase.h"


#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Blueprint/UserWidget.h"


UUserWidget* AC_PortBase::CurrentlyOpenWidget = nullptr;

// Sets default values
AC_PortBase::AC_PortBase()
{
	PrimaryActorTick.bCanEverTick = false;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;
	
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	
	PortMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	PortMesh->SetupAttachment(RootComponent);
	
	PortMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
}

// Called when the game starts or when spawned
void AC_PortBase::BeginPlay()
{
	Super::BeginPlay();
	
	BoxCollision->OnClicked.AddDynamic(this, 
		&AC_PortBase::OnBoxClicked);
	
	
}

void AC_PortBase::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	if (!Widgetclass)
	{
		return;
	}
	
	if (!WidgetInstance)
	{
		WidgetInstance = CreateWidget<UUserWidget>(
			GetWorld(),
			Widgetclass);
	}
	
	if (WidgetInstance && !WidgetInstance->IsInViewport())
	{
		WidgetInstance->AddToViewport();
	}
	
	if (CurrentlyOpenWidget)
	{
		CurrentlyOpenWidget->RemoveFromParent();
		CurrentlyOpenWidget = nullptr;
	}
	
	if (Widgetclass)
	{
		WidgetInstance = CreateWidget<UUserWidget>(
			GetWorld(),
			Widgetclass
			);

		if (WidgetInstance)
		{
			WidgetInstance->AddToViewport();

			CurrentlyOpenWidget = WidgetInstance;
		}
	}
}


