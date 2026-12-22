// Copyright 2026, Polina. All Rights Reserved.

#include "World/PoliLightSwitch.h"
#include "Components/StaticMeshComponent.h"
#include "Core/PoliCollisionChannels.h"
#include "Engine/Light.h"

APoliLightSwitch::APoliLightSwitch()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetCollisionResponseToChannel(ECC_PoliInteraction, ECR_Block);
	SetRootComponent(MeshComponent);
}

bool APoliLightSwitch::CanInteract(const APawn* InstigatorPawn) const
{
	return ControlledLight != nullptr;
}

void APoliLightSwitch::Interact(APawn* InstigatorPawn)
{
	ControlledLight->ToggleEnabled();
}

FText APoliLightSwitch::GetInteractionText(const APawn* InstigatorPawn) const
{
	return ControlledLight->IsEnabled() ? TurnOffText : TurnOnText;
}
