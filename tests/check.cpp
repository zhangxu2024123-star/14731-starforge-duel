#include "Pilot.h"
#include <cstdio>
using namespace sf;
static int passed=0,total=0;
static void expect(bool valid,const char* name){
    ++total;
    if(valid)++passed;
    std::printf("%s %02d %s\n",valid?"PASS":"FAIL",total,name);
}
static Game closeRange(int style=0,int dist=125){
    Game g;g.choice=style;g.startMatch();
    g.f[0].x=400;g.f[1].x=400+dist;
    return g;
}
static void frames(Game& g,int n,unsigned guard=0){
    while(n-->0)g.fight(0,guard);
}
static void attack(Game& g,unsigned button,int startup,unsigned guard=0){
    g.fight(button,guard);frames(g,startup,guard);
}
int main(){
    Game g;
    expect(g.page==Page::Title,"boot title");
    g.tick(Confirm);g.tick(Right|Toggle);g.tick(Confirm);
    expect(g.page==Page::Fight&&g.f[0].style==1&&g.f[1].style==0&&!g.hard,"select and switch difficulty");
    expect(g.f[0].hp==940&&g.f[1].hp==1160&&g.f[0].speed()==5&&g.f[1].speed()==4,"style stats");
    expect(g.reaction()==19,"standard interval");
    g.hard=true;
    expect(g.reaction()==10,"inferno interval");
    g.round=3;g.rage=true;
    expect(g.reaction()==3,"final rage interval");
    g.tick(Pause);g.tick(Heavy);
    expect(g.paused&&g.remaining==3600&&!g.stat[0].attacks,"pause protects timer and attacks");
    g.tick(Back);g.tick(Training);g.tick(Confirm);g.tick(Toggle);
    expect(g.page==Page::Fight&&g.practice&&g.f[1].act==Act::Guard&&g.remaining==3600,"training dummy toggle");
    g.f[1].hp=0;g.tick(0);
    expect(g.f[1].hp==1160&&!g.f[0].wins&&g.round==1,"practice KO resets");
    g=closeRange();g.fight(Light,0);frames(g,6);
    expect(g.f[0].winding()&&g.f[1].hp==940,"jab cannot hit at age six");
    g.fight(0,0);
    expect(g.f[0].active()&&g.f[1].hp==873&&g.f[1].lock==18,"age seven deals 67 and 18 stun");
    expect(g.f[1].iframe==5&&g.f[1].velocity==2&&g.f[1].act==Act::Hurt,"invulnerability and recoil");
    expect(g.freeze==4&&g.f[0].flux==34&&g.f[1].flux==30,"jab freeze and flux");
    const int tick=g.remaining;
    g.fight(Medium,0);frames(g,3);
    expect(g.remaining==tick&&g.f[0].queued==Drive&&g.f[0].age==7,"queue survives hit stop");
    g.fight(0,0);
    expect(g.f[1].x==527&&g.f[0].move==Jab&&g.f[1].hp==873,"push and no repeat, cancel not open");
    g.fight(0,0);
    expect(g.f[0].move==Drive&&g.f[0].age==0&&g.f[0].chain==1,"cancel opens at startup plus two");
    frames(g,12);
    expect(g.f[1].hp==785&&g.stat[0].best==2&&g.f[0].flux==52,"second hit floor(102 * 87 / 100)");
    g=closeRange(0,162);attack(g,Light,7);
    expect(!g.stat[0].hits&&g.gap()==148,"one beyond reach");
    g=closeRange(0,161);attack(g,Light,7);
    expect(g.stat[0].hits==1&&g.gap()==147,"inclusive reach");
    g=closeRange(1);attack(g,Light,5);
    expect(g.f[1].hp==1110&&g.f[1].lock==16,"lance jab");
    g=closeRange(1);attack(g,Medium,9);
    expect(g.f[1].hp==1081&&g.f[1].lock==20,"lance drive");
    g=closeRange(1);attack(g,Heavy,16);
    expect(g.f[1].hp==1032&&g.f[1].lock==25,"lance crush");
    g=closeRange();attack(g,Heavy,21);
    expect(g.f[1].hp==764&&g.f[1].lock==30,"maul crush");
    g=closeRange();attack(g,Light,7,Shield);
    expect(g.event==Event::Block&&g.f[1].hp==936&&g.f[1].armor==85&&g.f[1].regen==85,"late guard chips four");
    g=closeRange();g.f[0].rune=1;attack(g,Heavy,21,Shield);
    expect(g.f[1].armor==31&&g.f[1].hp==929,"splinter bonus 57 + 12");
    g=closeRange();g.f[1].armor=57;attack(g,Heavy,21,Shield);
    expect(g.event==Event::Block&&g.f[1].armor==1,"free regen before guard at tick 3600");
    g=closeRange();g.f[1].armor=57;g.f[1].regen=85;attack(g,Heavy,21,Shield);
    expect(g.event==Event::Break&&g.f[1].lock==55&&g.f[1].hp==896&&g.f[1].armor==0,"posture equality shatters");
    frames(g,64);
    expect(g.f[1].armor==65&&g.f[1].ready(),"post break armor recovery");
    g=closeRange();g.fight(Light,0);frames(g,2);frames(g,5,Shield);
    expect(g.event==Event::Parry&&g.f[1].hp==940&&g.f[1].flux==42&&g.f[0].lock==34&&g.f[0].armor==72,"last parry age four");
    g=closeRange();g.fight(Light,0);frames(g,1);frames(g,6,Shield);
    expect(g.event==Event::Block&&!g.stat[1].parries,"age five is ordinary block");
    g=closeRange();g.fight(Light,Heavy);frames(g,7);
    expect(g.event==Event::Counter&&g.f[1].hp==857,"interrupt floor(67 * 125 / 100)");
    g=closeRange();g.fight(Right|Step,Light);frames(g,5);
    expect(g.f[0].hp==1160&&g.f[0].iframe==5&&g.f[0].cool==43,"step through attack");
    frames(g,13);g.fight(Step,0);
    expect(g.stat[0].dodges==1&&g.f[0].cool==29,"no second step during cooldown");
    frames(g,28);g.fight(Step,0);
    expect(g.stat[0].dodges==2&&g.f[0].cool==48,"step reopens on tick 48");
    g=closeRange();g.f[0].flux=64;g.fight(Special,0);
    expect(!g.f[0].swinging()&&g.f[0].flux==64,"nova denied one short");
    g.f[0].flux=65;g.fight(Special|Heavy|Medium|Light,0);
    expect(g.f[0].move==Nova&&!g.f[0].flux&&g.f[0].iframe==6,"nova priority and exact cost");
    frames(g,13);
    expect(g.event==Event::Burst&&g.f[1].hp==660,"maul nova");
    g=closeRange(1);g.f[0].rune=2;g.f[0].flux=50;attack(g,Special,10);
    expect(g.f[1].hp==930&&!g.f[0].flux,"capacitor lance nova");
    g=closeRange();g.f[0].state(Act::Hurt,8);g.fight(Heavy,0);frames(g,7);
    expect(g.f[0].ready()&&g.f[0].queued==Empty,"buffer expires before eighth sample");
    g=closeRange();g.f[0].state(Act::Hurt,7);g.fight(Heavy,0);frames(g,6);
    expect(g.f[0].swinging()&&g.f[0].move==Crush,"buffer valid seventh sample");
    g=closeRange();g.f[0].x=1190;g.f[1].x=1195;g.separate();
    expect(g.gap()==110&&g.f[1].x==1175,"corner pushbox clamp");
    g=closeRange();g.f[1].hp=357;g.fight(0,0);
    expect(g.rage&&g.reaction()==7,"rage below 38 percent");
    g=closeRange();g.f[1].hp=358;g.fight(0,0);
    expect(!g.rage,"rage above threshold");
    g=closeRange();g.f[1].hp=1;attack(g,Light,7,Shield);
    expect(g.f[1].hp==1&&g.page==Page::Fight,"guard cannot chip KO");
    g=closeRange();g.f[1].hp=67;attack(g,Light,7);
    expect(g.f[1].hp==0&&g.page==Page::Forge&&g.f[0].wins==1,"exact lethal round one");
    g.tick(Right|Confirm);
    expect(g.round==2&&g.f[0].wins==1&&g.f[0].flux==40&&g.f[0].powerCost()==50&&g.f[1].hp==940,"forge carries score resets HP");
    g.remaining=1;g.f[0].hp=900;g.f[1].hp=850;g.tick(0);
    expect(g.page==Page::Forge&&g.winner==1,"timeout compares fractions not raw hp");
    g.tick(Confirm);g.remaining=1;g.f[1].armor=71;g.tick(0);
    expect(g.page==Page::Result&&g.winner==0&&g.round==3&&g.f[0].wins==2,"third-round armor tiebreak");
    g=closeRange();g.remaining=1;g.tick(0);
    expect(g.winner==1,"perfect tie belongs to defender CPU");
    g=closeRange();g.f[0].state(Act::Recoil,20);
    expect(g.cpu()==Light&&g.mind==Mind::Punish,"AI punishes recovery");
    for(bool win:{false,true}){
        g=Game{};
        while(g.clock<16000&&g.page!=Page::Result)g.tick(pilot(g,win));
        std::printf("auto=%s ticks=%d score=%d:%d hp=%d:%d hits=%d guards=%d parries=%d supers=%d best=%d history=%u\n",
            win?"win":"lose",g.clock,g.f[0].wins,g.f[1].wins,g.f[0].hp,g.f[1].hp,g.stat[0].hits,g.stat[0].guards,g.stat[0].parries,g.stat[0].supers,g.stat[0].best,g.history);
        expect(g.page==Page::Result&&g.winner==int(!win)&&g.f[g.winner].wins==2&&g.f[1-g.winner].hp==0,win?"pilot wins by KO":"reckless policy loses by KO");
        expect((g.history&1u)&&(g.history&8u)&&(g.history&18u),"multiple AI decisions");
        if(win)expect(g.stat[0].parries>0&&g.stat[0].best>=3&&g.stat[0].supers>0,"parry cancel special in real match");
        g.tick(Reset);
        expect(g.page==Page::Fight&&g.round==1&&!g.f[0].wins&&!g.f[1].wins&&!g.stat[0].hits&&!g.f[0].rune&&g.remaining==3600,"fresh rematch");
    }
    std::printf("{\"passed\":%d,\"total\":%d}\n",passed,total);
    return passed==total?0:1;
}
