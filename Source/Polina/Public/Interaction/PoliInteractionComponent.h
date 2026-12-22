// Copyright 2026, Polina. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PoliInteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPoliOnFocusChangedSignature, AActor*, NewFocusedActor);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class POLINA_API UPoliInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UPoliInteractionComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Interact();

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FPoliOnFocusChangedSignature OnFocusChanged;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	float InteractionRadius = 200.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	float MaxInteractionAngle = 60.0f;

	UPROPERTY(Transient)
	TObjectPtr<AActor> FocusedActor;

	void UpdateFocus();

	AActor* FindBestInteractable(const APawn* OwnerPawn) const;

	bool HasLineOfSight(const FVector& ViewLocation, const APawn* OwnerPawn, const AActor* Target) const;

};
