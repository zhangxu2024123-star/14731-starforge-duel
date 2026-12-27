#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Pilot.h"
#include "StarforgeMode.generated.h"

UCLASS()
class AStarforgeMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AStarforgeMode();
};

UCLASS()
class AForgeHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UTexture2D>> Art;
    sf::Game Duel;
    FString Route,Folder,Pending;
    TSet<FString> Frames;
    int32 Delay=32,Attempts=0,Errors=0;
    bool bStopped=false;
    unsigned Edges=0;
    double Budget=0;
    float S=1,X0=0,Y0=0;
    void Keys();
    void Verify();
    bool Snap(const FString& Tag,bool bPass);
    void Test(bool bPass,const FString& Label);
    void Paint();
    void Pose(int Style,int Index,float X,float Y,float Size,int Face,float Alpha=1,float Lean=0);
    void Box(float X,float Y,float W,float H,uint32 Tint,float Opacity=1);
    void Word(const FString& Str,float X,float Y,float Height,uint32 Tint,int Align=0);
    void Beam(float X,float Y,float U,float V,float Width,uint32 Tint,float Alpha=1);
};
