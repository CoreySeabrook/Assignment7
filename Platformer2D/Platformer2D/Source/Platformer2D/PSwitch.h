// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PSwitch.generated.h"

UENUM(BlueprintType)
enum class ECoinSwitchState : uint8
{
	Unknown		UMETA(DisplayName = "Unknown"),
	Unpressed	UMETA(DisplayName = "Unpressed"),
	Pressed		UMETA(DisplayName = "Pressed")
};

UCLASS()
class PLATFORMER2D_API APSwitch : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APSwitch();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UBoxComponent* BoxComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess), Category = "Components")
	class UPaperFlipbookComponent* FlipbookComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PSwitch flipbooks")
	class UPaperFlipbook* UnpressedFlipbook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "pSwitch flipbooks")
	class UPaperFlipbook* PressedFlipbook;

protected:
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void SetState(ECoinSwitchState newState);
public:
	ECoinSwitchState State;

};
