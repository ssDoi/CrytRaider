// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"

// Called when the game starts

UTriggerComponent::UTriggerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}

void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();

    UE_LOG(LogTemp, Display, TEXT("Trigger Componenet Alive"));

// ...
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* Actor = GetAcceptagbleActor();
	if(Actor !=nullptr)
	{
		UPrimitiveComponent* Component  = Cast<UPrimitiveComponent>(Actor->GetRootComponent());
		//해당 컴포넌트의 물리시뮬레이션을 끈다.
		if(Component != nullptr)
		{
			Component->SetSimulatePhysics(false);
		}
		//해당 액터를 이 컴포넌트와 붙인다.
		Actor->AttachToComponent(this, FAttachmentTransformRules::KeepWorldTransform);
		Mover->SetShouldMove(true);
	}
	else
	{
		Mover->SetShouldMove(false);
	}

}

void UTriggerComponent::SetMover(UMover* NewMover)
{
	Mover = NewMover;
}

AActor* UTriggerComponent::GetAcceptagbleActor() const
{
	
	TArray<AActor*> Actors;
    GetOverlappingActors(Actors);

	for(AActor* Actor : Actors)
	{
		if(Actor->ActorHasTag(AcceptableAcctorTag) && !Actor->ActorHasTag("Grabbed"))
		{
			return Actor;
		}
		
	}
	return nullptr;
}