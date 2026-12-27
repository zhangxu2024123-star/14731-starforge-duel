#include "StarforgeMode.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"

namespace {
constexpr uint32 Ink=0x100f23,Milk=0xfff0cf,Gold=0xffc365,Ember=0xff7542,
                 Frost=0x66f5f4,Lilac=0xcac4e7,Slate=0x39304e;
FLinearColor ForgeColor(uint32 Value,float Alpha=1)
{
    auto C=FLinearColor::FromSRGBColor(FColor(uint8(Value>>16),uint8(Value>>8),uint8(Value)));
    C.A=Alpha;return C;
}
uint32 Crest(int Style){return Style?Frost:Ember;}
}

void AForgeHUD::Box(float X,float Y,float W,float H,uint32 Tint,float Opacity)
{
    DrawRect(ForgeColor(Tint,Opacity),X0+X*S,Y0+Y*S,W*S,H*S);
}
void AForgeHUD::Beam(float X,float Y,float U,float V,float Width,uint32 Tint,float Alpha)
{
    DrawLine(X0+X*S,Y0+Y*S,X0+U*S,Y0+V*S,ForgeColor(Tint,Alpha),Width*S);
}
void AForgeHUD::Word(const FString& Str,float X,float Y,float Height,uint32 Tint,int Align)
{
    UFont* Font=UEngine::GetLargeFont();
    float W=0,H=0;
    GetTextSize(Str,W,H,Font,1);
    float K=Height/FMath::Max(1.f,H);
    K=FMath::Min(K,(Align==0?1180.f:540.f)/FMath::Max(1.f,W));
    const float Start=X0+(X-W*K*(1-Align)*.5f)*S;
    DrawText(Str,ForgeColor(Ink,.8f),Start,Y0+(Y+1.8f)*S,Font,K*S);
    DrawText(Str,ForgeColor(Tint),Start,Y0+Y*S,Font,K*S);
}
void AForgeHUD::Pose(int Style,int Index,float X,float Y,float Size,int Face,float Alpha,float Lean)
{
    if(!Art[2+Style])return;
    const float LeftEdge=Face>0?184.f:328.f;
    DrawTexture(Art[2+Style],X0+S*(X-LeftEdge*Size),Y0+S*(Y-296*Size),S*512*Size,S*320*Size,
        (float(Index%4)+(Face<0?.999f:.001f))*.25f,(float(Index/4)+.002f)/3.f,Face*.2495f,.332f,
        FLinearColor(1,1,1,Alpha),BLEND_Translucent,1,false,Lean,FVector2D(LeftEdge/512.f,.925));
}

void AForgeHUD::Paint()
{
    using sf::Page;
    using sf::Act;
    const auto& G=Duel;
    const float Time=G.clock/60.f;
    const float Drift=11*FMath::Sin(.44f*Time);
    auto Layer=[&](int I,float X,float Y,float W,float H){
        if(Art[I])DrawTexture(Art[I],X0+X*S,Y0+Y*S,W*S,H*S,0,0,1,1);
    };
    Layer(0,-14+Drift,-8,1308,736);
    for(int I=0;I<67;++I){
        float X=FMath::Fmod(I*327.f+Time*31.f,1290.f);
        float Y=497-FMath::Fmod(Time*(18+I%29)+I*73.f,450.f);
        Beam(X,Y,X+2,Y-3,I%3+1.f,I%3?Gold:Ember,.68f);
    }
    Layer(1,0,0,1280,720);
    auto Strip=[&](const FString& Hint){
        Box(0,654,1280,66,Ink,.97f);Box(0,654,1280,2,Gold);
        Word(Hint,640,675,22,Milk);
    };
    auto Header=[&](const FString& Title,const FString& Hint){
        Box(0,0,1280,137,Ink,.93f);Box(0,135,1280,2,Gold);
        Word(Title,640,15,55,Milk);Word(Hint,640,85,24,Gold);
    };
    auto Ring=[&](float X,float Y,float Rx,float Ry,uint32 Tint,float Alpha,float Width){
        for(int I=0;I<40;++I){
            const float A=I*.15707963f,B=A+.15707963f;
            Beam(X+Rx*FMath::Cos(A),Y+Ry*FMath::Sin(A),X+Rx*FMath::Cos(B),Y+Ry*FMath::Sin(B),Width,Tint,Alpha);
        }
    };
    auto Names=[](int Style){return Style?TEXT("LYRA"):TEXT("BRONT");};
    if(G.page==Page::Title){
        Box(0,0,1280,720,Ink,.24f);
        Pose(0,2,198,579,1.49f,1,1,-2);
        Pose(1,11,1082,579,1.48f,-1,1,2);
        Box(301,190,678,253,Ink,.92f);
        Box(301,190,678,3,Gold);Box(301,440,678,3,Gold);
        Word(TEXT("O R R E R Y     /     V I I"),640,214,24,Gold);
        Word(TEXT("STARFORGE"),640,253,90,Milk);
        Word(TEXT("D   U   E   L"),640,360,44,Gold);
        Box(419,516,442,64,Ink,.97f);
        Box(419,516,6,64,Ember);Box(855,516,6,64,Frost);
        Word(TEXT("ENTER    /    ARCADE"),640,531,31,Milk);
        Strip(TEXT("T    TRAINING            FIRST TO TWO   /   60 SECONDS            J   K   L    ATTACK"));
        return;
    }
    if(G.page==Page::Select){
        Header(G.practice?TEXT("TRAINING   /   SELECT ARMOR"):TEXT("CHOOSE YOUR CHAMPION"),
            G.practice?TEXT("H   TOGGLE DUMMY GUARD IN TRAINING"):G.hard?TEXT("H   DIFFICULTY     /     INFERNO"):TEXT("H   DIFFICULTY     /     STANDARD"));
        for(int I=0;I<2;++I){
            const float X=I?937.f:343.f;const bool Chosen=G.choice==I;
            const uint32 Tone=Chosen?Crest(I):Lilac;
            Ring(X,484,195,31,Tone,Chosen?1.f:.4f,3);
            Pose(I,Chosen?2:0,X,486,1.12f,I?-1:1,Chosen?1.f:.7f);
            Box(X-251,510,502,115,Ink,.95f);Box(X-251,510,502,Chosen?6:2,Tone);
            Word(I?TEXT("LYRA    /    STAR LANCE"):TEXT("BRONT    /    SUN MAUL"),X,530,29,Tone);
            Word(I?TEXT("940 HP     5F JAB     FAST CANCELS"):TEXT("1160 HP     7F JAB     GUARD CRUSH"),X,578,21,Milk);
            if(Chosen)Word(TEXT("P1"),X,146,27,Tone);
        }
        Strip(TEXT("A   /   D    SELECT                 ENTER    LOCK IN                 B    TITLE"));
        return;
    }
    const auto& A=G.f[0];const auto& B=G.f[1];
    const auto& Stats=G.stat[0];
    if(G.page==Page::Forge||G.page==Page::Result){
        const bool Victory=G.winner==0;
        const auto& Champ=G.f[G.winner];
        const bool Ended=G.page==Page::Result;
        Box(0,0,1280,720,Ink,.44f);
        Header(Ended?(Victory?TEXT("VICTORY"):TEXT("DEFEAT")):(Victory?TEXT("ROUND WON"):TEXT("ROUND LOST")),
            FString::Printf(TEXT("P1    %d    /    %d    CPU          |          %s  PREVAILS"),A.wins,B.wins,Names(Champ.style)));
        Pose(Champ.style,2,279,574,1.45f,1);
        Box(506,189,702,387,Ink,.95f);
        Box(506,189,702,4,Crest(Champ.style));
        if(Ended){
            Word(TEXT("YOUR MATCH   /   TOTALS"),857,224,32,Gold);
            Word(FString::Printf(TEXT("%d   HITS             %d   BEST CHAIN"),Stats.hits,Stats.best),857,302,27,Milk);
            Word(FString::Printf(TEXT("%d   PARRIES         %d   COUNTERS"),Stats.parries,Stats.counters),857,362,27,Milk);
            Word(FString::Printf(TEXT("%d   BREAKS          %d   NOVA CASTS"),Stats.breaks,Stats.supers),857,422,27,Milk);
            Word(G.hard?TEXT("INFERNO   /   FIRST TO TWO"):TEXT("STANDARD   /   FIRST TO TWO"),857,510,21,Lilac);
            Strip(TEXT("ENTER   /   R    REMATCH                         B    TITLE"));
        }else{
            Word(TEXT("TEMPER YOUR NEXT ROUND"),857,220,30,Gold);
            for(int I=0;I<2;++I){
                float Y=294+I*116.f;
                Box(550,Y,615,95,G.temper==I?Slate:Ink);
                if(G.temper==I)Box(550,Y,6,95,Crest(I));
                Word(I?TEXT("D    /    CAPACITOR"):TEXT("A    /    SPLINTER"),857,Y+10,27,Crest(I));
                Word(I?TEXT("40 OPENING FLUX    /    NOVA COST 50"):TEXT("+12 POSTURE DAMAGE ON BLOCK"),857,Y+53,21,Milk);
            }
            Word(G.round==1?TEXT("RIVAL    /    CAPACITOR"):TEXT("RIVAL    /    SPLINTER"),857,530,19,Lilac);
            Strip(TEXT("A   /   D    TEMPER                 ENTER    NEXT ROUND                 B    TITLE"));
        }
        return;
    }
    const bool Burst=G.fx&&G.event==sf::Event::Burst;
    if(Burst)Box(0,0,1280,720,Ink,.49f);
    const float Kick=G.freeze?((G.freeze%2)?2.f:-2.f):0.f;
    for(int I=1;I>=0;--I){
        const auto& F=G.f[I];const uint32 Tone=Crest(F.style);
        const int Face=I?-1:1;
        const float X=F.x+Kick,Y=562.f-3*I;
        const float Breath=FMath::Sin(3.7f*Time+I)*.007f;
        const int PoseID=F.swinging()?(F.winding()?2:F.active()?3+int(F.move):8):
            F.act==Act::Guard?11:F.act==Act::Roll?7:F.act==Act::Broken?10:
            F.act==Act::Hurt||F.act==Act::Recoil?9:F.walk?1:0;
        const float Size=(F.style?.84f:.89f)+Breath;
        const float Tilt=F.act==Act::Roll?Face*22.f:F.act==Act::Broken?-Face*19.f:
            F.walk?F.walk*3.f+2*FMath::Sin(Time*20):F.winding()?-Face*6.f:0.f;
        Ring(X,Y,84,10,Ink,.7f,15);Ring(X,Y,90,13,Tone,.68f,1.6f);
        if(F.act==Act::Roll||F.active()){
            for(int J=3;J>0;--J)Pose(F.style,PoseID,X-F.dir*J*14,Y,Size,Face,.12f,Tilt);
        }
        Pose(F.style,PoseID,X,Y,Size,Face,F.iframe&&G.clock%4==0?.7f:1.f,Tilt);
        if(F.act==Act::Guard){
            Ring(X+Face*62,Y-124,31,102,Frost,.85f,4);
            Ring(X+Face*62,Y-124,23,88,Milk,.75f,2);
        }
        if(F.winding()){
            const float Progress=F.age/float(F.data().start);
            Beam(X,Y-280,X+Face*F.data().reach*Progress,Y-280,4,Tone);
            Ring(X+Face*34,Y-181,12+Progress*18,12+Progress*18,Tone,1,3);
        }
        if(F.active()){
            const float Z=X+Face*F.data().reach;
            Beam(X+Face*36,Y-130,Z,Y-150,12,Tone,.48f);
            Beam(X+Face*36,Y-130,Z,Y-150,3,Milk);
        }
    }
    if(G.fx){
        const uint32 Tone=G.event==sf::Event::Parry?Frost:Burst?Milk:Gold;
        const float V=1-G.fx/22.f;
        const float Radius=(Burst?145.f:87.f)*(.46f+V);
        const float X=float(G.contact),Y=415.f;
        Ring(X,Y,Radius,Radius,Tone,1-V,3);
        for(int I=0;I<24;++I){
            float Theta=I*2.4f;
            float DX=Radius*FMath::Cos(Theta),DY=Radius*FMath::Sin(Theta);
            float Stretch=I%3?.86f:1.6f;
            Beam(X+DX*.25f,Y+DY*.25f,X+DX*Stretch,Y+DY*Stretch,I%3?2.f:5.f,Tone,1-V);
        }
        const TCHAR* Marks[]={TEXT(""),TEXT("IMPACT"),TEXT("COUNTER"),TEXT("BLOCK"),TEXT("PARRY"),TEXT("SHATTER"),TEXT("NOVA")};
        const float CX=FMath::Clamp(X,158.f,1122.f);
        Box(CX-122,198,244,50,Ink,.91f);
        Word(Marks[int(G.event)],CX,205,34,Tone);
    }
    Box(0,0,1280,137,Ink,.93f);Box(0,136,1280,2,Slate);
    const TCHAR* Moves[]={TEXT("JAB"),TEXT("DRIVE"),TEXT("CRUSH"),TEXT("NOVA")};
    const TCHAR* States[]={TEXT("READY"),TEXT("GUARD"),TEXT("EVADE"),TEXT("ATTACK"),TEXT("HIT STUN"),TEXT("BROKEN"),TEXT("RECOIL"),TEXT("DOWN")};
    const TCHAR* Minds[]={TEXT("STALK"),TEXT("BRACE"),TEXT("EVADE"),TEXT("STRIKE"),TEXT("PUNISH"),TEXT("CHASE"),TEXT("RECOVER")};
    for(int I=0;I<2;++I){
        const auto& F=G.f[I];const uint32 Tone=Crest(F.style);
        const float X=I?735.f:33.f;
        auto Gauge=[&](float Y,float H,float Fraction,uint32 Col){
            Box(X,Y,512,H,Slate);
            Box(X+(I?512*(1-Fraction):0),Y,512*Fraction,H,Col);
        };
        Word(FString::Printf(TEXT("%s   /   %s     %d HP"),I?TEXT("CPU"):TEXT("P1"),Names(F.style),F.hp),X,11,26,Milk,1);
        for(int J=0;J<2;++J)Box(X+456+J*32,17,24,15,J<F.wins?Gold:Slate);
        Gauge(46,16,float(F.hp)/F.maxHP(),Tone);
        Gauge(70,6,F.armor*.01f,Gold);
        Gauge(84,6,F.flux*.01f,F.flux>=F.powerCost()?Frost:Lilac);
        Box(X+(I?100-F.powerCost():F.powerCost())*5.12f,81,2,12,Milk);
        Word(FString::Printf(TEXT("ARMOR %d     FLUX %d / %d     STEP %dF"),F.armor,F.flux,F.powerCost(),F.cool),X,100,19,Lilac,1);
        if(F.chain>=2)Word(FString::Printf(TEXT("%d   CHAIN"),F.chain),X+256,144,37,Tone);
        FString Verb=States[int(F.act)];
        if(F.swinging())Verb=FString::Printf(TEXT("%s   %s  %dF"),Moves[int(F.move)],F.active()?TEXT("LIVE"):F.winding()?TEXT("START"):TEXT("END"),F.age);
        Box(X,589,512,45,Ink,.9f);
        Word(Verb,X+256,599,23,Tone);
    }
    Word(G.practice?TEXT("LAB"):FString::Printf(TEXT("RND  %d"),G.round),640,10,21,Gold);
    Word(G.practice?TEXT("--"):FString::FromInt((G.remaining+59)/60),640,35,54,Milk);
    Word(G.practice?(G.dummyBlock?TEXT("GUARD"):TEXT("IDLE")):(G.rage?TEXT("RAGE"):Minds[int(G.mind)]),640,101,19,G.rage?Ember:Lilac);
    Word(G.practice?TEXT("H   DUMMY"):G.hard?TEXT("INFERNO"):TEXT("STANDARD"),640,601,19,Milk);
    Strip(TEXT("A D   MOVE      J K L   ATTACK      I   NOVA      SPACE   GUARD      SHIFT   STEP      P   PAUSE      R   RETRY      B   TITLE"));
    if(G.paused){
        Box(0,0,1280,720,Ink,.77f);
        Word(TEXT("PAUSED"),640,221,67,Gold);
        Word(TEXT("PARRY   /   GUARD IN THE LAST FIVE FRAMES"),640,338,25,Milk);
        Word(TEXT("LINK   /   ON HIT, CHAIN J > K > L OR I"),640,386,25,Milk);
        Word(TEXT("P   RESUME        R   RESET        B   TITLE"),640,472,22,Frost);
    }
}
