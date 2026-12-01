// Fill out your copyright notice in the Description page of Project Settings.


#include "PSwitch.h"

#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"
#include "PlatformerGameModeBase.h"

// Setting the default values
APSwitch::APSwitch()
	:State(ECoinSwitchState::Unknown)
	, PressedFlipbook(nullptr)
	, UnpressedFlipbook(nullptr)
	, BoxComponent(nullptr)
	, FlipbookComponent(nullptr)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the Sphere component and set it as the root component
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("PSwitchBoxComponent");
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxComponent->SetCollisionProfileName("BlockAllDynamic");
	BoxComponent->SetSimulatePhysics(false);
	BoxComponent->SetNotifyRigidBodyCollision(false);
	BoxComponent->BodyInstance.bLockXRotation = true;
	BoxComponent->BodyInstance.bLockYRotation = true;
	BoxComponent->BodyInstance.bLockZRotation = true;
	BoxComponent->BodyInstance.bLockYTranslation = true;
	BoxComponent->OnComponentHit.AddDynamic(this, &APSwitch::OnHit);
	RootComponent = BoxComponent;

	// Create the Flipbook component and attach it to the root component
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>("PSwitchFlipbook");
	FlipbookComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FlipbookComponent->SetCollisionProfileName("NoCollision");
	FlipbookComponent->SetupAttachment(RootComponent);

	Tags.Add("PSwitch");
}

// Called when the game starts or when spawned
void APSwitch::BeginPlay()
{
	Super::BeginPlay();

	State = ECoinSwitchState::Unpressed;
}

// Called every frame
void APSwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APSwitch::SetState(ECoinSwitchState newState)
{
	if (State != newState)
		State = newState;
	UPaperFlipbook* flipbook = nullptr;

	if (State == ECoinSwitchState::Unpressed)
	{
		flipbook = UnpressedFlipbook;
	}
	else if (State == ECoinSwitchState::Pressed)
	{
		flipbook = PressedFlipbook;
	}

	FlipbookComponent->SetFlipbook(flipbook);
	FlipbookComponent->PlayFromStart();
}

void APSwitch::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor->ActorHasTag("MarioCharacter"))
	{
		if (Hit.Normal.Z <= -0.7f)
		{
			// Mario landed on PSwitch
			if (State == ECoinSwitchState::Unpressed)
			{
				SetState(ECoinSwitchState::Pressed);
				BoxComponent->SetCollisionProfileName("NoCollision");
				// activate OnCoinSwitchPressed from game base
				APlatformerGameModeBase* gameMode = GetWorld()->GetAuthGameMode<APlatformerGameModeBase>();
				if (gameMode != nullptr)
				{
					gameMode->OnCoinSwitchPressed();
				}
			}
		}
	}


}

