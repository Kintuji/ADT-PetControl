#include "UPetObedienceComponent.h"
#include "TimerManager.h"
#include "Engine/Engine.h"

UUPetObedienceComponent::UUPetObedienceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UUPetObedienceComponent::BeginPlay()
{
	Super::BeginPlay();

	Will = GetOwner()->FindComponentByClass<UUPetWillComponent>();

	if (!Will)
	{
		UE_LOG(LogTemp, Warning, TEXT("PetObedience: no PetWill component on %s"), *GetOwner()->GetName());
	}
}

void UUPetObedienceComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorld()->GetTimerManager().ClearTimer(OrderTimerHandle);

	Super::EndPlay(EndPlayReason);
}


void UUPetObedienceComponent::ReceiveAndCalculateOrder(EPetAction NewOrder, bool bNewHasPlayerOrderDirection, FVector NewPlayerOrderDirection)
{
	if (!Will) return;

	CurrentOrder = NewOrder;

	OrderedScore = Will->Scores.FindRef(NewOrder);
	HighestScore = Will->HighestWillScore;
	
	Resistance   = FMath::Max(0.0f, HighestScore - OrderedScore);
	Margin = Obedience - Resistance;
	
	bObeys = Margin >= 0.0f;

	GetWorld()->GetTimerManager().ClearTimer(OrderTimerHandle);

	if (bObeys)
	{
		bHasOrder = true;
		
		DynamicObeysObedienceHandler();
		
		bHasPlayerOrderDirection = bNewHasPlayerOrderDirection;
		PlayerOrderDirection = bNewHasPlayerOrderDirection ? NewPlayerOrderDirection : FVector::ZeroVector;

		GetWorld()->GetTimerManager().SetTimer(
			OrderTimerHandle,
			this,
			&UUPetObedienceComponent::ClearOrder,
			OrderDuration,
			false);
	}
	else
	{
		DynamicRefuseObedienceHandler();
		bHasOrder = false;
		bHasPlayerOrderDirection = false;
	}

	PrintDebug();

	OnOrderChanged.Broadcast();
}

void UUPetObedienceComponent::ClearOrder()
{
	GetWorld()->GetTimerManager().ClearTimer(OrderTimerHandle);

	if (!bHasOrder) return;

	bHasOrder = false;
	bHasPlayerOrderDirection = false;

	OnOrderChanged.Broadcast();
}

void UUPetObedienceComponent::DynamicObeysObedienceHandler()
{
	CurrentObeys++;
	CurrentRefuses = 0;
	
	if (ConsecutiveObeys <= CurrentObeys)
	{
		Obedience = FMath::Clamp(Obedience + ObeysPoints, 0.0f, 1.0f);
		CurrentObeys = 0;
	}
}

void UUPetObedienceComponent::DynamicRefuseObedienceHandler()
{
	CurrentRefuses++;
	CurrentObeys = 0;
	
	if (ConsecutiveRefuses <= CurrentRefuses)
	{
		Obedience = FMath::Clamp(Obedience - RefusesPoints, 0.0f, 1.0f);
		CurrentRefuses = 0;
	}
}

void UUPetObedienceComponent::PrintDebug() const
{
	if (!GEngine) return;

	GEngine->AddOnScreenDebugMessage(6, 3.0f, FColor::Magenta,
		FString::Printf(TEXT("Order: %s  ordered %.2f  \nhighest %.2f  resist %.2f  margin %.2f"),
			*UEnum::GetValueAsString(CurrentOrder), OrderedScore, HighestScore, Resistance, Margin));

	GEngine->AddOnScreenDebugMessage(7, 3.0f, bObeys ? FColor::Green : FColor::Red,
		bObeys ? TEXT("\nOBEYS") : TEXT("\nREFUSES"));
	
	GEngine->AddOnScreenDebugMessage(8, 3.0f, FColor::Purple,
		FString::Printf(TEXT("Obedience: %.2f"), Obedience));
}
