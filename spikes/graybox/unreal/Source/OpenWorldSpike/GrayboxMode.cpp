#include "GrayboxMode.h"
#include "GrayboxFixture.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace {
const FVector SpawnLocation(0.0, 0.0, 120.0);
const FRotator SpawnRotation(0.0, 0.0, 0.0);
// Canonical +X east/+Y north/+Z up; Unreal +Y south. 1 m = 100 cm.
FVector ToUE(FVector M) { return FVector(M.X * 100.0, -M.Y * 100.0, M.Z * 100.0); }
}

AGrayboxCharacter::AGrayboxCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("View"));
    Camera->SetupAttachment(GetCapsuleComponent());
    Camera->SetRelativeLocation(FVector(0, 0, 64));
    Camera->bUsePawnControlRotation = true;
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = 450.0f;
}

void AGrayboxCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("MoveForward", this, &AGrayboxCharacter::Forward);
    Input->BindAxis("MoveRight", this, &AGrayboxCharacter::Right);
    Input->BindAxis("Turn", this, &APawn::AddControllerYawInput);
    Input->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
    Input->BindAction("ResetPosition", IE_Pressed, this, &AGrayboxCharacter::ResetPosition);
    Input->BindAction("ExitGame", IE_Pressed, this, &AGrayboxCharacter::ExitGame);
}

void AGrayboxCharacter::Forward(float Value)
{
    AddMovementInput(GetActorForwardVector(), Value);
}
void AGrayboxCharacter::Right(float Value)
{
    AddMovementInput(GetActorRightVector(), Value);
}
void AGrayboxCharacter::ResetPosition()
{
    GetCharacterMovement()->StopMovementImmediately();
    SetActorLocationAndRotation(SpawnLocation, SpawnRotation, false, nullptr, ETeleportType::TeleportPhysics);
    if (Controller) Controller->SetControlRotation(SpawnRotation);
}
void AGrayboxCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (FMath::Abs(GetActorLocation().X) > 7400.0 ||
        FMath::Abs(GetActorLocation().Y) > 7400.0 ||
        GetActorLocation().Z < -100.0) ResetPosition();
}
void AGrayboxCharacter::ExitGame()
{
    if (APlayerController* PC = Cast<APlayerController>(Controller))
        UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
}

void AGrayboxHUD::DrawHUD()
{
    Super::DrawHUD();
    DrawRect(FLinearColor(0.025f, 0.04f, 0.065f, 0.88f), 16, 16, 380, 96);
    DrawText(TEXT("OPEN WORLD | P1-02 GRAYBOX"), FLinearColor::White, 28, 24, nullptr, 1.05f);
    DrawText(TEXT("WASD move | Mouse look | R reset | Esc exit"), FLinearColor::White, 28, 47, nullptr, 0.9f);
    if (APawn* Pawn = GetOwningPawn())
    {
        const FVector P = Pawn->GetActorLocation() / 100.0;
        DrawText(FString::Printf(TEXT("Seed 1001 | X %.1f m  Y %.1f m  Z %.1f m"), P.X, -P.Y, P.Z),
            FLinearColor::White, 28, 72, nullptr, 0.9f);
    }
}

AGrayboxMode::AGrayboxMode()
{
    DefaultPawnClass = AGrayboxCharacter::StaticClass();
    HUDClass = AGrayboxHUD::StaticClass();
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Cube = Mesh.Object;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    GrayboxMaterial = Material.Object;
}

void AGrayboxMode::RestartPlayer(AController* NewPlayer)
{
    if (NewPlayer && !NewPlayer->GetPawn())
        RestartPlayerAtTransform(NewPlayer, FTransform(SpawnRotation, SpawnLocation));
}

bool AGrayboxMode::Box(const FString& Label, FVector CenterM, FVector SizeM, FLinearColor Color, bool bSolid)
{
    if (!Cube) return false;
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AStaticMeshActor* Actor = GetWorld()->SpawnActor<AStaticMeshActor>(ToUE(CenterM), FRotator::ZeroRotator, Params);
    if (!Actor) return false;
    Actor->Tags.Add(FName(*Label));
    UStaticMeshComponent* Mesh = Actor->GetStaticMeshComponent();
    Mesh->SetMobility(EComponentMobility::Movable);
    Mesh->SetStaticMesh(Cube);
    Actor->SetActorScale3D(SizeM); // engine basic cube is 100 cm on each axis
    Mesh->SetCollisionProfileName(bSolid ? TEXT("BlockAll") : TEXT("NoCollision"));
    Mesh->SetGenerateOverlapEvents(false);
    if (GrayboxMaterial)
    {
        if (UMaterialInstanceDynamic* MID = Mesh->CreateDynamicMaterialInstance(0, GrayboxMaterial))
            MID->SetVectorParameterValue(TEXT("Color"), Color);
    }
    Mesh->SetMobility(EComponentMobility::Static);
    return true;
}

void AGrayboxMode::StartPlay()
{
    if (!bBuilt)
    {
        bBuilt = true;
        if (!Cube)
        {
            UE_LOG(LogTemp, Error, TEXT("GRAYBOX_MISSING_CUBE"));
        }
        Box(TEXT("Ground"), FVector(0,0,-0.25), FVector(150,150,0.5), FLinearColor(0.34f,0.38f,0.32f), true);
        Box(TEXT("StreetX"), FVector(0,0,0.01), FVector(150,12,0.02), FLinearColor(0.12f,0.14f,0.16f), false);
        Box(TEXT("StreetY"), FVector(0,0,0.025), FVector(12,150,0.02), FLinearColor(0.12f,0.14f,0.16f), false);
        const FLinearColor Colors[] = { FLinearColor(0.42f,0.45f,0.51f), FLinearColor(0.57f,0.49f,0.41f), FLinearColor(0.36f,0.43f,0.47f) };
        int Index = 0;
        int Spawned = 0;
        for (const auto& B : GrayboxFixture::Buildings)
        {
            if (Box(UTF8_TO_TCHAR(B.Id), FVector(B.X,B.Y,B.Height*0.5), FVector(B.Width,B.Depth,B.Height), Colors[Index++%3], true)) ++Spawned;
        }
        GetWorld()->SpawnActor<ASkyAtmosphere>();
        if (ADirectionalLight* Sun = GetWorld()->SpawnActor<ADirectionalLight>(FVector::ZeroVector, FRotator(-45,-35,0)))
        {
            UDirectionalLightComponent* Light = Cast<UDirectionalLightComponent>(Sun->GetLightComponent());
            if (Light)
            {
                Light->SetMobility(EComponentMobility::Movable);
                Light->SetIntensity(50000.0f);
                Light->bAtmosphereSunLight = true;
            }
        }
        if (ASkyLight* Sky = GetWorld()->SpawnActor<ASkyLight>())
        {
            Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
            Sky->GetLightComponent()->SetIntensity(1.0f);
            Sky->GetLightComponent()->RecaptureSky(); // once at boot only
        }
        UE_LOG(LogTemp, Display, TEXT("GRAYBOX_FIXTURE seed=%d expected_buildings=%d spawned_buildings=%d"), GrayboxFixture::Seed, GrayboxFixture::Count, Spawned);
        if (Spawned != GrayboxFixture::Count) UE_LOG(LogTemp, Error, TEXT("GRAYBOX_BUILDING_COUNT_MISMATCH"));
    }
    Super::StartPlay();
}
