#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "ForgeLabMode.generated.h"

UCLASS()
class AForgeLabMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AForgeLabMode();
};

UCLASS()
class AForgeLabHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
private:
    UPROPERTY(Transient)
    TObjectPtr<UTexture2D> Study;
    float CursorX=310.f;
};
