#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GrayboxMode.generated.h"

class UCameraComponent;
class UStaticMesh;
class UMaterialInterface;

UCLASS()
class OPENWORLDSPIKE_API AGrayboxCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AGrayboxCharacter();
    void Tick(float DeltaSeconds) override;
    void SetupPlayerInputComponent(UInputComponent* Input) override;
private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCameraComponent> Camera;
    void Forward(float Value);
    void Right(float Value);
    void ResetPosition();
    void ExitGame();
};

UCLASS()
class OPENWORLDSPIKE_API AGrayboxHUD : public AHUD
{
    GENERATED_BODY()
public:
    void DrawHUD() override;
};

UCLASS()
class OPENWORLDSPIKE_API AGrayboxMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AGrayboxMode();
    void StartPlay() override;
    void RestartPlayer(AController* NewPlayer) override;
private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> Cube;
    UPROPERTY()
    TObjectPtr<UMaterialInterface> GrayboxMaterial;
    void Box(const FString& Label, FVector CenterM, FVector SizeM, FLinearColor Color, bool bSolid);
    bool bBuilt = false;
};
