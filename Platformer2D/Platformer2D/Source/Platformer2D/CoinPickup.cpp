// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinPickup.h"
#include "PaperFlipbookComponent.h"

#include "PlatformerGameModeBase.h"


ACoinPickup::ACoinPickup()
	: StaticCoinFlipbook(nullptr)
{
	State = EPickupState::Active;
	Type = EPickupType::Coin;
	Tags.Add("CoinPickup");
}

void ACoinPickup::UseStaticCoin()
{
	//TO DO
	UPaperFlipbook* flipbook = nullptr;

	flipbook = StaticCoinFlipbook;

	FlipbookComponent->SetFlipbook(flipbook);
	FlipbookComponent->PlayFromStart();
}

void ACoinPickup::BeginPlay()
{
	Super::BeginPlay();

	FlipbookComponent->PlayFromStart();
}
