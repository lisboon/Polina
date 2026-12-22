// Copyright 2026, Polina. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/PoliInteractable.h"
#include "PoliLightSwitch.generated.h"

class ALight;
class UStaticMeshComponent;

UCLASS()
class POLINA_API APoliLightSwitch : public AActor, public IPoliInteractable
{
	GENERATED_BODY()

public:

	APoliLightSwitch();

	virtual bool CanInteract(const APawn* InstigatorPawn) const override;

	virtual void Interact(APawn* InstigatorPawn) override;

	virtual FText GetInteractionText(const APawn* InstigatorPawn) const override;

protected:

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(EditInstanceOnly, Category = "Light Switch")
	TObjectPtr<ALight> ControlledLight;

	UPROPERTY(EditDefaultsOnly, Category = "Light Switch")
	FText TurnOnText;

	UPROPERTY(EditDefaultsOnly, Category = "Light Switch")
	FText TurnOffText;

};
