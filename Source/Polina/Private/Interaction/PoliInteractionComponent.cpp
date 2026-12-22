// Copyright 2026, Polina. All Rights Reserved.

#include "Interaction/PoliInteractionComponent.h"
#include "Interaction/PoliInteractable.h"
#include "Core/PoliCollisionChannels.h"
#include "GameFramework/Controller.h"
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
	APawn* OwnerPawn = CastChecked<APawn>(GetOwner());
	AActor* NewFocusedActor = FindBestInteractable(OwnerPawn);

	if (NewFocusedActor != FocusedActor)
	{
		FocusedActor = NewFocusedActor;
		OnFocusChanged.Broadcast(FocusedActor);
	}

#if !UE_BUILD_SHIPPING
	if (PoliInteraction::bDebugDraw)
	{
		DrawDebugSphere(GetWorld(), OwnerPawn->GetActorLocation(), InteractionRadius, 16, FColor::Green);

		if (FocusedActor)
		{
			DrawDebugBox(GetWorld(), FocusedActor->GetActorLocation(), FVector(20.0f), FColor::Blue);
		}
	}
#endif
}

AActor* UPoliInteractionComponent::FindBestInteractable(const APawn* OwnerPawn) const
{
	const AController* OwnerController = OwnerPawn->GetController();

	if (!OwnerController)
	{
		return nullptr;
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	OwnerController->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector ViewDirection = ViewRotation.Vector();

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerPawn);

	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps, OwnerPawn->GetActorLocation(), FQuat::Identity, ECC_PoliInteraction, FCollisionShape::MakeSphere(InteractionRadius), QueryParams);

	AActor* BestActor = nullptr;
	float BestDot = FMath::Cos(FMath::DegreesToRadians(MaxInteractionAngle));

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Candidate = Overlap.GetActor();
		const IPoliInteractable* Interactable = Cast<IPoliInteractable>(Candidate);

		if (!Interactable || !Interactable->CanInteract(OwnerPawn))
		{
			continue;
		}

		const FVector ToCandidate = (Candidate->GetActorLocation() - ViewLocation).GetSafeNormal();
		const float Dot = FVector::DotProduct(ViewDirection, ToCandidate);

		if (Dot > BestDot && HasLineOfSight(ViewLocation, OwnerPawn, Candidate))
		{
			BestDot = Dot;
			BestActor = Candidate;
		}
	}

	return BestActor;
}

bool UPoliInteractionComponent::HasLineOfSight(const FVector& ViewLocation, const APawn* OwnerPawn, const AActor* Target) const
{
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerPawn);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, Target->GetActorLocation(), ECC_Visibility, QueryParams);

	return !bHit || Hit.GetActor() == Target;
}
