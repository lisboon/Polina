// Copyright 2026, Polina. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PoliInteractable.generated.h"

class APawn;

UINTERFACE(MinimalAPI)
class UPoliInteractable : public UInterface
{
	GENERATED_BODY()
};

class POLINA_API IPoliInteractable
{
	GENERATED_BODY()

public:

	virtual bool CanInteract(const APawn* InstigatorPawn) const = 0;

	virtual void Interact(APawn* InstigatorPawn) = 0;

	virtual FText GetInteractionText(const APawn* InstigatorPawn) const = 0;

};
