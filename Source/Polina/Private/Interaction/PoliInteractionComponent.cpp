// Copyright 2026, Polina. All Rights Reserved.

#include "Interaction/PoliInteractionComponent.h"
#include "Interaction/PoliInteractable.h"
#include "Core/PoliCollisionChannels.h"
#include "GameFramework/Pawn.h"
#include "Engine/OverlapResult.h"
#include "DrawDebugHelpers.h"
#include "HAL/IConsoleManager.h"

namespace PoliInteraction
{
	static bool bDebugDraw = false;
	static FAutoConsoleVariableRef CVarDebugDraw(
		TEXT("Polina.Interaction.DebugDraw"),
		bDebugDraw,
		TEXT("Draws the interaction search sphere and the focused actor."),
		ECVF_Cheat);
}

UPoliInteractionComponent::UPoliInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
}

void UPoliInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateFocus();
}

void UPoliInteractionComponent::Interact()
{
	APawn* OwnerPawn = CastChecked<APawn>(GetOwner());
	IPoliInteractable* Interactable = Cast<IPoliInteractable>(FocusedActor);

	if (Interactable && Interactable->CanInteract(OwnerPawn))
	{
		Interactable->Interact(OwnerPawn);
	}
}

void UPoliInteractionComponent::UpdateFocus()
{
	AActor* NewFocusedActor = nullptr;

	APawn* OwnerPawn = CastChecked<APawn>(GetOwner());
	const FVector Origin = OwnerPawn->GetActorLocation();
	const FVector ViewDirection = OwnerPawn->GetControlRotation().Vector();

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerPawn);

	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps, Origin, FQuat::Identity, ECC_PoliInteraction, FCollisionShape::MakeSphere(InteractionRadius), QueryParams);

	float BestDot = FMath::Cos(FMath::DegreesToRadians(MaxInteractionAngle));

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Candidate = Overlap.GetActor();
		const IPoliInteractable* Interactable = Cast<IPoliInteractable>(Candidate);

		if (!Interactable || !Interactable->CanInteract(OwnerPawn))
		{
			continue;
		}

		const FVector ToCandidate = (Candidate->GetActorLocation() - Origin).GetSafeNormal();
		const float Dot = FVector::DotProduct(ViewDirection, ToCandidate);

		if (Dot > BestDot && HasLineOfSight(OwnerPawn, Candidate))
		{
			BestDot = Dot;
			NewFocusedActor = Candidate;
		}
	}

	if (NewFocusedActor != FocusedActor)
	{
		FocusedActor = NewFocusedActor;
		OnFocusChanged.Broadcast(FocusedActor);
	}

#if !UE_BUILD_SHIPPING
	if (PoliInteraction::bDebugDraw)
	{
		DrawDebugSphere(GetWorld(), Origin, InteractionRadius, 16, FColor::Green);

		if (FocusedActor)
		{
			DrawDebugBox(GetWorld(), FocusedActor->GetActorLocation(), FVector(20.0f), FColor::Blue);
		}
	}
#endif
}

bool UPoliInteractionComponent::HasLineOfSight(const APawn* OwnerPawn, const AActor* Target) const
{
	FVector EyeLocation;
	FRotator EyeRotation;
	OwnerPawn->GetActorEyesViewPoint(EyeLocation, EyeRotation);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerPawn);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, EyeLocation, Target->GetActorLocation(), ECC_Visibility, QueryParams);

	return !bHit || Hit.GetActor() == Target;
}
