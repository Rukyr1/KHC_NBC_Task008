#include "Item.h"

// Sets default values
AItem::AItem()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	// CreateDefaultSubobject: 컴포넌트를 생성해주는 함수
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	/*static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Props/SM_Chair.SM_Chair"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Resources/Materials/M_Metal_Gold.M_Metal_Gold"));
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}*/

	PrimaryActorTick.bCanEverTick = true;
	RotationSpeed = 90.0f;
}

void AItem::BeginPlay()
{
	Super::BeginPlay();

	OnItemPickedUP();

	//SetActorLocation(FVector(300.0f, 200.0f, 100.0f));
	//SetActorRotation(FRotator(0.0f, 90.0f, 0.0f)); // Pitch, Yaw, Roll 순(x,y,z가 아니라 y,z,x축이다)
	//SetActorScale3D(FVector(2.0f));

	// 위와 같이 다르게 작성할 수 있다
	/*FVector NewLocation(FVector(300.0f, 200.0f, 100.0f));
	FRotator NewRotation(0.0f, 90.0f, 0.0f);
	FVector NewScale(2.0f);
	
	FTransform NewTransform(NewRotation, NewLocation, NewScale);

	SetActorTransform(NewTransform);*/
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(0.0f, RotationSpeed, 0.0f) * DeltaTime);
	}
}

void AItem::ResetActorPosition()
{
	SetActorLocation(FVector::ZeroVector);
}

float AItem::GetRotationSpeed() const
{
	return RotationSpeed;
}

// [LifeCycle 함수]
// 생성자 = 메모리에 생김. 딱 한번 호출.
// PostInitiallizeComponents() - 컴포넌트가 완성된 직후 호출. 컴포넌트 끼리 데이터 주고 받기, 상호작용
// BeginPlay() - 배치(Spawn) 직후
// Tick(float DeltaFime) - 매 프레임마다 호출됨.
// Destroyed() - 삭제가 되기 직전에 호출된다.
// EndPlay() - 게임 종료, 파괴(Destroyed()), 레벨 전환