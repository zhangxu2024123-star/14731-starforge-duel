#include "StarforgeMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "ImageUtils.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

AStarforgeMode::AStarforgeMode()
{
    DefaultPawnClass=nullptr;
    HUDClass=AForgeHUD::StaticClass();
}

void AForgeHUD::BeginPlay()
{
    Super::BeginPlay();
    for(const TCHAR* File:{TEXT("Orrery.png"),TEXT("Bridge.png"),TEXT("Maul.png"),TEXT("Lance.png")}){
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::Combine(FPaths::ProjectContentDir(),TEXT("Forge"),File)));
    }
    FParse::Value(FCommandLine::Get(),TEXT("AutoRoute="),Route);
    if(Route==TEXT("win") || Route==TEXT("lose")){
        Folder=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Proof"));
        IFileManager::Get().MakeDirectory(*Folder,true);
        Test(Art.Num()==4 && Art[0] && Art[1] && Art[2] && Art[3],TEXT("load four atlases"));
    }else Route.Empty();
}

void AForgeHUD::Keys()
{
    auto* Pad=GetOwningPlayerController();
    if(!Pad)return;
    auto Press=[&](FKey Key,unsigned Bit){if(Pad->WasInputKeyJustPressed(Key))Edges|=Bit;};
    Press(EKeys::J,sf::Light);Press(EKeys::K,sf::Medium);Press(EKeys::L,sf::Heavy);Press(EKeys::I,sf::Special);
    Press(EKeys::LeftShift,sf::Step);Press(EKeys::Enter,sf::Confirm);Press(EKeys::T,sf::Training);
    Press(EKeys::H,sf::Toggle);Press(EKeys::R,sf::Reset);Press(EKeys::B,sf::Back);Press(EKeys::P,sf::Pause);
    Press(EKeys::A,sf::Left);Press(EKeys::D,sf::Right);Press(EKeys::SpaceBar,sf::Shield);
    unsigned Held=0;
    if(Pad->IsInputKeyDown(EKeys::A))Held|=sf::Left;
    if(Pad->IsInputKeyDown(EKeys::D))Held|=sf::Right;
    if(Pad->IsInputKeyDown(EKeys::SpaceBar))Held|=sf::Shield;
    Budget+=FMath::Min(.1,double(GetWorld()->GetDeltaSeconds()));
    while(Budget>=1./60.){
        Duel.tick(Held|Edges);Edges=0;Budget-=1./60.;
    }
}

void AForgeHUD::Test(bool bPass,const FString& Label)
{
    if(!bPass)++Errors;
    const auto& A=Duel.f[0];const auto& B=Duel.f[1];const auto& Stats=Duel.stat[0];
    UE_LOG(LogTemp,Display,TEXT("PROOF %s %s %s tick=%d round=%d hp=%d/%d score=%d:%d flux=%d hits=%d guards=%d parries=%d best=%d casts=%d aiMask=%u"),
        bPass?TEXT("PASS"):TEXT("FAIL"),*Route,*Label,Duel.clock,Duel.round,A.hp,B.hp,A.wins,B.wins,A.flux,Stats.hits,Stats.guards,Stats.parries,Stats.best,Stats.supers,Duel.history);
}

bool AForgeHUD::Snap(const FString& Tag,bool bPass)
{
    if(Frames.Contains(Tag))return false;
    Frames.Add(Tag);
    Test(bPass,Tag);
    Pending=Folder/(Route+TEXT("_")+Tag+TEXT(".png"));
    IFileManager::Get().Delete(*Pending,false,true,true);
    FScreenshotRequest::RequestScreenshot(Pending,false,false);
    Delay=4;Attempts=0;
    return true;
}

void AForgeHUD::Verify()
{
    if(bStopped)return;
    if(Delay>0){--Delay;return;}
    if(!Pending.IsEmpty()){
        if(FScreenshotRequest::IsScreenshotRequested()||IFileManager::Get().FileSize(*Pending)<1024){
            if(++Attempts<240)return;
            Test(false,TEXT("capture timeout"));
        }
        Pending.Empty();
    }
    const bool bWin=Route==TEXT("win");
    auto& G=Duel;
    for(int Frame=0;Frame<4;++Frame){
        const auto& A=G.f[0];const auto& B=G.f[1];const auto& Stats=G.stat[0];
        if(G.page==sf::Page::Title && Snap(TEXT("01_title"),G.clock==0))return;
        if(G.page==sf::Page::Select && G.since==8 && Snap(TEXT("02_select"),G.choice==int(bWin)&&G.hard))return;
        if(G.page==sf::Page::Fight){
            if(G.round==1 && G.since==26){
                // The maul pilot opens with an advancing heavy before its first walk.
                const bool bAdvanced=bWin?Stats.steps>0:(Stats.attacks>0 && A.move==sf::Crush);
                if(Snap(TEXT("03_approach"),bAdvanced && A.x>393 && G.gap()<494))return;
            }
            if(!bWin && G.fx>0){
                if(G.source==1 && A.act==sf::Act::Hurt && Snap(TEXT("04_punished"),A.hp<A.maxHP()&&G.stat[1].hits>0))return;
                if(G.source==0 && B.act==sf::Act::Hurt && Snap(TEXT("05_retaliate"),B.hp<B.maxHP()&&Stats.hits>0))return;
                if(G.source==1 && G.event==sf::Event::Burst && Snap(TEXT("06_enemy_nova"),G.stat[1].supers>0))return;
            }
            if(bWin && G.fx>0){
                if(G.event==sf::Event::Parry && G.source==1 && Snap(TEXT("04_deflect"),Stats.parries>0&&B.act==sf::Act::Recoil))return;
                if(G.source==0 && A.chain>=2 && Snap(TEXT("05_chain"),Stats.best>=2&&B.hp<B.maxHP()))return;
                if(G.event==sf::Event::Burst && G.source==0 && Snap(TEXT("06_nova"),Stats.supers>0&&B.hp<B.maxHP()))return;
            }
            if(G.round==2 && G.since==36 && Snap(TEXT("08_round2"),A.wins+B.wins==1&&A.rune==2&&G.reaction()==8))return;
            if(G.round==2 && G.rage && Snap(TEXT("09_overdrive"),B.hp*100<=B.maxHP()*38&&G.reaction()==5))return;
        }
        if(G.page==sf::Page::Forge && G.since==10 && Snap(TEXT("07_forge"),G.temper==1&&A.wins+B.wins==1))return;
        if(G.page==sf::Page::Result){
            if(Snap(bWin?TEXT("10_victory"):TEXT("10_defeat"),G.winner==int(!bWin)&&G.f[G.winner].wins==2&&G.f[1-G.winner].hp==0))return;
            Test(Stats.attacks>0&&Stats.steps>0&&Stats.hits>0&&Frames.Num()>=7,TEXT("input and contact"));
            Test((G.history&1u)&&(G.history&18u)&&(G.history&8u),TEXT("cpu stalk defend-or-punish strike"));
            if(bWin)Test(Stats.best>=3&&Stats.parries>0&&Stats.supers>0&&Frames.Num()>=9,TEXT("advanced mechanics"));
            G.tick(sf::Reset);
            Test(G.page==sf::Page::Fight&&G.round==1&&!A.wins&&!B.wins&&A.hp==A.maxHP()&&B.hp==B.maxHP()&&!Stats.hits&&G.remaining==sf::limit,TEXT("rematch"));
            bStopped=true;
        }else if(G.clock>16000){
            Test(false,TEXT("timeout"));bStopped=true;
        }else G.tick(sf::pilot(G,bWin));
        if(bStopped){
            if(!Errors){UE_LOG(LogTemp,Display,TEXT("PROOF COMPLETE %s"),*Route);}
            FPlatformMisc::RequestExit(false);
            return;
        }
    }
}

void AForgeHUD::DrawHUD()
{
    Super::DrawHUD();
    if(!Canvas||!Canvas->SizeX||!Canvas->SizeY||Art.Num()!=4)return;
    S=FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f);
    X0=(Canvas->SizeX-1280*S)*.5f;Y0=(Canvas->SizeY-720*S)*.5f;
    if(Route.IsEmpty())Keys();else Verify();
    Paint();
}
