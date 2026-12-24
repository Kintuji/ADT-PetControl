#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UPetWillComponent.h"
#include "UPetObedienceComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOrderChanged);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ADT_PROJ_API UUPetObedienceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UUPetObedienceComponent();

	UPROPERTY(BlueprintAssignable, Category = "Obedience|Events")
	FOnOrderChanged OnOrderChanged;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Search")
	bool bHasPlayerOrderDirection = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Search")
	FVector PlayerOrderDirection = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Search", meta = (ClampMin = "0"))
	float OrderSearchDistance = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Tuning", meta = (ClampMin = "0", ClampMax = "1"))
	float Obedience = 0.5f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Tuning")
	float ObeysPoints = 0.05f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Tuning")
	float RefusesPoints = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Tuning", meta = (ClampMin = "0.1"))
	float OrderDuration = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Decision")
	int ConsecutiveObeys = 2;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Obedience|Decision")
	int ConsecutiveRefuses = 4;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Decision")
	bool bHasOrder = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Decision")
	EPetAction CurrentOrder = EPetAction::Follow;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Decision")
	bool bObeys = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Debug")
	float OrderedScore = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Debug")
	float HighestScore = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Debug")
	float Resistance = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obedience|Debug")
	float Margin = 0.0f;

	UFUNCTION(BlueprintCallable, Category = "Obedience")
	void ReceiveAndCalculateOrder(EPetAction NewOrder, bool bNewHasPlayerOrderDirection = false, FVector NewPlayerOrderDirection = FVector::ZeroVector);
	
	UFUNCTION(BlueprintCallable, Category = "Obedience")
	void ClearOrder();
	
	UFUNCTION(BlueprintCallable, Category = "Obedience")
	void DynamicObeysObedienceHandler();
	
	UFUNCTION(BlueprintCallable, Category = "Obedience")
	void DynamicRefuseObedienceHandler();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY()
	TObjectPtr<UUPetWillComponent> Will;

	FTimerHandle OrderTimerHandle;

	int CurrentObeys = 0;
	int CurrentRefuses = 0;

	void PrintDebug() const;
};
