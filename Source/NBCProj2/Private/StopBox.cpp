// Fill out your copyright notice in the Description page of Project Settings.


#include "StopBox.h"
#include "Components/Widget.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/Button.h"
#include "SpartaCharacter.h"

// Sets default values
AStopBox::AStopBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
    SetRootComponent(Scene);

    Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
    Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    Collision->SetupAttachment(Scene);

    StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
    StaticMesh->SetupAttachment(Scene);

	StopWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("StopWidget"));
	StopWidget->SetupAttachment(StaticMesh);
	StopWidget->SetWidgetSpace(EWidgetSpace::Screen);



}

// Called when the game starts or when spawned
void AStopBox::BeginPlay()
{
	Super::BeginPlay();
	if (StopWidget)
	{
		StopWidget->SetHiddenInGame(true);
	}
	Collision->OnComponentBeginOverlap.AddDynamic(this, &AStopBox::OnItemOverlap);
	Collision->OnComponentEndOverlap.AddDynamic(this, &AStopBox::OnItemEndOverlap);
}

// Called every frame
void AStopBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AStopBox:: OnItemOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		
		if (StopWidget)
		{
			StopWidget->SetHiddenInGame(false);
		}


	}
}

void AStopBox::OnItemEndOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (StopWidget)
	{
		StopWidget->SetHiddenInGame(true);
	}
}