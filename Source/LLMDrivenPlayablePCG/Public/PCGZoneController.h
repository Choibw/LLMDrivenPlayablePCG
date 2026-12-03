// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PCGZoneController.generated.h"

class UPCGComponent;
class UPCGGraph;
class USplineComponent;
class UMaterialInterface;

class IHttpRequest;
class IHttpResponse;

class AZoneEnemySpawner;
class AZoneGoalPoint;
class AZoneDangerArea;
class AStaticMeshActor;

UENUM(BlueprintType)
enum class EZonePathType : uint8
{
    Main,
    Branch,
    Shortcut
};

USTRUCT(BlueprintType)
struct FZonePathData
{
    GENERATED_BODY()

    // 길의 종류. 현재 프로토타입에서는 Main만 사용
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Path")
    EZonePathType PathType = EZonePathType::Main;

    // Zone 내부 0~1 비율 좌표 기반의 Spline 제어점들
    // 예: (0.0, 0.5) = Zone 왼쪽 중앙, (1.0, 0.5) = Zone 오른쪽 중앙
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Path")
    TArray<FVector2D> NormalizedPathPoints;

    // 길 폭. 현재는 확장용 데이터로 두고, 나중에 PCG Graph Parameter에 연결
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Path", meta = (ClampMin = "0.0"))
    float PathWidth = 500.0f;
};

UENUM(BlueprintType)
enum class EZoneAreaType : uint8
{
    Spawn,
    Combat,
    Goal,
    Danger
};

USTRUCT(BlueprintType)
struct FZoneAreaData
{
    GENERATED_BODY()

    // 구역의 의미. 현재 프로토타입에서는 Spawn / Combat / Goal 중심으로 사용
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area")
    EZoneAreaType AreaType = EZoneAreaType::Combat;

    // Zone 내부 0~1 비율 좌표 기반의 구역 중심 위치
    // 예: (0.5, 0.5) = Zone 중앙, (0.1, 0.5) = Zone 왼쪽 중앙
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area")
    FVector2D NormalizedCenter = FVector2D(0.5f, 0.5f);

    // Zone 크기 기준의 구역 반지름 비율
    // 예: 0.1이면 Zone의 짧은 축 기준 약 10% 크기의 반지름으로 사용 가능
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float NormalizedRadius = 0.1f;

    // 구역 내부 오브젝트/디테일 배치 밀도. 현재는 확장용 데이터
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float DetailDensity = 0.5f;
};

USTRUCT(BlueprintType)
struct FZoneGenerationData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone")
    FVector ZoneCenter = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone", meta = (ClampMin = "0.0"))
    FVector2D ZoneSize = FVector2D(10000.0f, 10000.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone Data")
    FName Theme = FName(TEXT("forest"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone Data", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float TreeDensity = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone Data", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float RockDensity = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone Data", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float GrassDensity = 0.7f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Path")
    FZonePathData MainPath;

    // 여러 경로의 데이터를 보관하는 배열
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Path")
    TArray<FZonePathData> Paths;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area")
    TArray<FZoneAreaData> Areas;
};

UCLASS()
class LLMDRIVENPLAYABLEPCG_API APCGZoneController : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APCGZoneController();

public:	
    DECLARE_MULTICAST_DELEGATE_TwoParams(FOnZoneRequestFinished, bool, const FString&);

    FOnZoneRequestFinished OnZoneRequestFinished;

    DECLARE_MULTICAST_DELEGATE_OneParam(FOnZoneRequestStatusChanged, const FString&);

    FOnZoneRequestStatusChanged OnZoneRequestStatusChanged;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
    TObjectPtr<AActor> BaseEnvironmentPCGActor;

    UPROPERTY(EditAnywhere, Category = "PCG|Theme")
    TMap<FName, TObjectPtr<UPCGGraph>> BaseEnvironmentThemeGraphs;

    UPROPERTY(EditAnywhere, Category = "PCG|Theme")
    TObjectPtr<AStaticMeshActor> GroundPlane;

    UPROPERTY(EditAnywhere, Category = "PCG|Theme")
    TMap<FName, TObjectPtr<UMaterialInterface>> GroundMaterialsByTheme;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
    TObjectPtr<AActor> PathPCGActor;

    // 각 경로의 Spline과 PCG를 구성할 BP 클래스
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Path|Classes")
    TSubclassOf<AActor> PathPCGClass;

    // Spawn 구역 환경을 생성할 Area PCG BP 클래스
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area|Classes")
    TSubclassOf<AActor> SpawnAreaPCGClass;

    // Combat 구역 환경을 생성할 Area PCG BP 클래스
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area|Classes")
    TSubclassOf<AActor> CombatAreaPCGClass;

    // Goal 구역 환경을 생성할 Area PCG BP 클래스
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Area|Classes")
    TSubclassOf<AActor> GoalAreaPCGClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay Marker")
    TSubclassOf<AActor> SpawnPointClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay Marker")
    TSubclassOf<AActor> EnemySpawnPointClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay Marker")
    TSubclassOf<AActor> GoalPointClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay")
    TSubclassOf<AActor> EnemySpawnerClass;

    UPROPERTY(EditAnywhere, Category = "Zone|Gameplay")
    TSubclassOf<AZoneDangerArea> DangerAreaClass;

    // 에디터에서 직접 바꿀 값들
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone Data")
    FZoneGenerationData CurrentZoneData;

    // 경로와 게임플레이 마커가 사용하는 기준 높이
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Zone Generation")
    float ZoneBaseHeight = 407.0f;

    UPROPERTY(EditAnywhere, Category = "Zone|Path", meta = (ClampMin = "1.0"))
    float PathAssetBaseWidth = 390.0f;

    UPROPERTY(EditAnywhere, Category = "Zone|Path",
        meta = (ClampMin = "0.0"))
    float PathExclusionPadding = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Backend")
    FString BackendUrl = TEXT("http://127.0.0.1:8000/generate-zone");

    UPROPERTY(EditAnywhere, Category = "Backend",
        meta = (ClampMin = "1.0"))
    float BackendRequestTimeoutSeconds = 180.0f;

    UPROPERTY(EditAnywhere, Category = "Zone Generation",
        meta = (ClampMin = "1.0"))
    float PCGGenerationTimeoutSeconds = 120.0f;

    // 테스트 임시변수/ 질문&답변
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Backend")
    FString TestNPCQuestion = TEXT("");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Backend")
    FString TestPlayerAnswer = TEXT("");

public:
    // 에디터/블루프린트에서 눌러서 적용할 함수
    // Zone 생성 전체 흐름을 시작하는 함수
    UFUNCTION(CallInEditor, BlueprintCallable, Category = "Zone Generation")
    void GenerateZone();

    // 테스트 임시함수
    UFUNCTION(CallInEditor, BlueprintCallable, Category = "Backend")
    void LoadSampleZoneJson();

    UFUNCTION(CallInEditor, BlueprintCallable, Category = "Backend")
    void RequestZoneDataFromBackend();

    // 질문·답변 배열을 백엔드로 전송
    // 반환값은 응답 성공이 아니라 요청 시작 여부
    bool RequestZoneDataFromDialogue(
        const TArray<FString>& Questions,
        const TArray<FString>& Answers
    );

    UFUNCTION(CallInEditor, BlueprintCallable, Category = "Gameplay")
    void MovePlayerToSpawnPoint();

    bool RespawnPlayerAtSpawnPoint();

protected:
    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;

private:
    UPROPERTY()
    TObjectPtr<UPCGComponent> BaseEnvironmentPCGComponent;

    // 생성된 액터들을 기억해뒀다가 다음 생성 전에 지우기 위한 액터 배열
    UPROPERTY()
    TArray<TObjectPtr<AActor>> SpawnedGameplayMarkers;

    /*
    * ApplyGameplayMarkers()에서 Spawn Area 마커를 만들었을 때
    * 그 Actor를 따로 기억해두는 변수
    */
    UPROPERTY()
    TObjectPtr<AActor> SpawnPointActor;

    UPROPERTY()
    TObjectPtr<AActor> GoalPointActor;

    UPROPERTY()
    TArray<TObjectPtr<AActor>> SpawnedEnemySpawners;

    // 자동 생성한 Area PCG Actor들을 재생성 시 정리하기 위한 배열
    UPROPERTY()
    TArray<TObjectPtr<AActor>> SpawnedAreaPCGActors;

    // 자동 생성한 경로 Actor들을 재생성 시 정리하기 위한 배열
    UPROPERTY()
    TArray<TObjectPtr<AActor>> SpawnedPathPCGActors;

    // 현재 JSON에서 요구하는 전체 Combat 구역 수
    UPROPERTY(VisibleAnywhere, Category = "Gameplay|Combat")
    int32 ExpectedCombatAreaCount = 0;

    // 생성과 타입 확인에 성공하여 완료 이벤트를 추적하는 스포너
    UPROPERTY()
    TSet<TObjectPtr<AZoneEnemySpawner>> RegisteredCombatSpawners;

    // 완료한 스포너를 기록하여 중복 완료 집계 방지
    UPROPERTY()
    TSet<TObjectPtr<AZoneEnemySpawner>> ClearedCombatSpawners;

    bool bBackendRequestInProgress = false;

    // 이번 생성에서 아직 완료되지 않은 PCG들
    TSet<TWeakObjectPtr<UPCGComponent>> PendingPCGComponents;

    int32 TotalPCGComponentCount = 0;

    bool bZoneGenerationInProgress = false;
    bool bRegisteringPCGComponents = false;
    bool bZoneGenerationFailed = false;

    // 이번 맵 생성이 백엔드 응답에서 시작됐는지
    bool bWaitingForBackendPCG = false;

    FTimerHandle PCGGenerationTimeoutHandle;

private:
    void UpdateZoneBoundsFromBaseEnvironment();

    // CurrentZoneData의 기본 환경 밀도값을 Base Environment PCG에 적용하는 내부 함수
    void ApplyBaseEnvironmentPCG();

    void ApplyPathPCG();

    // 이전에 자동 생성한 경로 Actor와 PCG 생성물 정리
    void ClearSpawnedPathPCGActors();

    void ApplyAreaPCG();

    void ClearSpawnedAreaPCGActors();

    bool ApplyZoneJsonString(const FString& JsonString);

    EZonePathType ParsePathType(const FString& PathTypeString) const;

    EZoneAreaType ParseAreaType(const FString& AreaTypeString) const;

    void OnZoneDataResponseReceived(
        FHttpRequestPtr Request,
        FHttpResponsePtr Response,
        bool bWasSuccessful
    );

    // 게임플레이 연동 함수들

    void ClearSpawnedGameplayMarkers();

    void ApplyGameplayMarkers();

    void HandleCombatAreaCleared(class AZoneEnemySpawner* ClearedSpawner);

    // 전체 전투 완료 여부를 확인하고 Goal 활성화
    void UpdateGoalActivation();

    void FinishBackendRequest(
        bool bSuccess,
        const FString& Message
    );

    void ObservePCGGeneration(UPCGComponent* PCGComponent);

    UFUNCTION()
    void HandlePCGGenerationCompleted(UPCGComponent* PCGComponent);

    UFUNCTION()
    void HandlePCGGenerationCancelled(UPCGComponent* PCGComponent);

    void TryFinishZoneGeneration();

    void HandlePCGGenerationTimeout();

    void ClearPCGGenerationTracking(bool bCancelPending);

    void MarkZoneGenerationFailed(const FString& Reason);

    void AddEnvironmentExclusion(AActor* MarkerActor, float Radius);

    void AddPathEnvironmentExclusion(
        AActor* PathActor,
        USplineComponent* SplineComponent,
        float PathWidth
    );
};
