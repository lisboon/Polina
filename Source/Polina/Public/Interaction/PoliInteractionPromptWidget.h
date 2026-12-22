// Copyright 2026, Polina. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PoliInteractionPromptWidget.generated.h"

class UTextBlock;

UCLASS(Abstract)
class POLINA_API UPoliInteractionPromptWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UFUNCTION()
	void SetTarget(AActor* NewTarget);

protected:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> PromptRoot;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ActionText;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	FVector WorldOffset = FVector(0.0f, 0.0f, 20.0f);

	UPROPERTY(Transient)
	TObjectPtr<AActor> Target;

	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

};
