#include "ForgeLabMode.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "ImageUtils.h"
#include "InputCoreTypes.h"
#include "Misc/Paths.h"

AForgeLabMode::AForgeLabMode()
{
    DefaultPawnClass=nullptr;
    HUDClass=AForgeLabHUD::StaticClass();
}

void AForgeLabHUD::BeginPlay()
{
    Super::BeginPlay();
    Study=FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Forge/Orrery.png"));
}

void AForgeLabHUD::DrawHUD()
{
    Super::DrawHUD();
    if(!Canvas)return;
    const float S=FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f);
    if(auto* Control=GetOwningPlayerController()){
        const int Delta=int(Control->IsInputKeyDown(EKeys::D))-int(Control->IsInputKeyDown(EKeys::A));
        CursorX=FMath::Clamp(CursorX+Delta*GetWorld()->GetDeltaSeconds()*240.f,105.f,1175.f);
    }
    if(Study)DrawTexture(Study,0,0,1280*S,720*S,0,0,1,1);
    DrawRect(FLinearColor(.01f,.01f,.04f,.94f),0,0,1280*S,164*S);
    DrawText(TEXT("STARFORGE   /   TRAINING BLOCKOUT"),FLinearColor::White,54*S,34*S,nullptr,2.6f*S);
    DrawText(TEXT("A / D   slide marker     |     TODO   combat clock, attacks, defense, opponent, rounds"),FLinearColor::Yellow,54*S,105*S,nullptr,1.45f*S);
    DrawRect(FLinearColor(.01f,.01f,.04f),0,555*S,1280*S,165*S);
    DrawRect(FLinearColor::Yellow,(CursorX-40)*S,399*S,80*S,156*S);
    DrawRect(FLinearColor::White,897*S,399*S,80*S,156*S);
    // TODO implement the rules in PROBLEM.md and replace both markers.
}
