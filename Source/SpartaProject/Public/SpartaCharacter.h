// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpartaCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UWidgetComponent;
struct FInputActionValue;

UCLASS()
class SPARTAPROJECT_API ASpartaCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASpartaCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	UWidgetComponent* OverheadWidget;
	
	UFUNCTION(BlueprintPure, Category = "HP")
	float GetHealth() const;
	UFUNCTION(BlueprintCallable, Category = "HP")
	void AddHealth(float Amount);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HP")
	float MaxHealth;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HP")
	float Health;
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(
		float DamageAmount, 
		struct FDamageEvent const& DamageEvenet, 
		AController* EventInstigator, 
		AActor* DamageCauser) override;

	UFUNCTION()
	void Move(const FInputActionValue& Value); // const: 참조된 객체는 수정X
	// 참조로 가져오는이유는 참조로 가져오지 않으면 객체의 모든 데이터를 복사해서 가져오기 때문
	UFUNCTION()
	void StartJump(const FInputActionValue& value);
	UFUNCTION()
	void StopJump(const FInputActionValue& value);
	UFUNCTION()
	void Look(const FInputActionValue& value);
	UFUNCTION()
	void StartSprint(const FInputActionValue& value);
	UFUNCTION()
	void StopSprint(const FInputActionValue& value);
	
	void OnDeath();
	void UpdateOverheadHP();

private:
	float NormalSpeed; // 현재 속도
	float SprintSpeedMultiplier; // 곱할 속도
	float SprintSpeed; // 질주 속도
};
