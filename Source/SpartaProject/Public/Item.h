// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

UCLASS()
class SPARTAPROJECT_API AItem : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItem();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Components")
	// VisibleAnywhere: 수정 불가능
	// BlueprintReadOnly: 읽기(get)만 가능, set 불가능
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Componenets")
	// EditAnywhere: Class Default에서도 인스턴스에서도 수정 가능
	// BlueprintReadWrite: get, set 둘다 가능
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Properties")
	// EditDefaultsOnly: Class Defult에서만 수정 가능(EditInstanceInly: 인스턴스에서만 수정 가능)
	float RotationSpeed;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Item|Actions")
	// BlueprintCallable: BP에서 이 함수 호출 가능
	void ResetActorPosition();
	
	UFUNCTION(BlueprintPure, Category = "Item|Properties")
	// BlueprintPure: BP에서 값만 반환
	float GetRotationSpeed() const;

	UFUNCTION(BlueprintImplementableEvent, Category = "Item|Event")
	// BlueprintImplementableEvent: BP에서 구현하지만 C++에서도 호출이 가능
	void OnItemPickedUP();
};


// [LifeCycle 함수]
// 생성자 = 메모리에 생김. 딱 한번 호출.
// PostInitiallizeComponents() - 컴포넌트가 완성된 직후 호출. 컴포넌트 끼리 데이터 주고 받기, 상호작용
// BeginPlay() - 배치(Spawn) 직후
// Tick(float DeltaFime) - 매 프레임마다 호출됨.
// Destroyed() - 삭제가 되기 직전에 호출된다.
// EndPlay() - 게임 종료, 파괴(Destroyed()), 레벨 전환
