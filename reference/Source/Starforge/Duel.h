#pragma once
// Fixed 60-Hz deterministic rules. No engine, clock, random device or asset dependency.
#include <algorithm>
#include <cstdlib>
#include <cstdint>
namespace sf {
enum class Page { Title, Select, Fight, Forge, Result };
enum class Act { Free, Guard, Roll, Attack, Hurt, Broken, Recoil, Down };
enum class Mind { Stalk, Brace, Evade, Strike, Punish, Chase, Recover };
enum class Event { None, Strike, Counter, Block, Parry, Break, Burst };
enum Move { Jab, Drive, Crush, Nova, Empty };
enum Button : unsigned {
 Left=1, Right=2, Shield=4, Step=8, Light=16, Medium=32, Heavy=64, Special=128,
 Confirm=256, Training=512, Toggle=1024, Reset=2048, Back=4096, Pause=8192
};
struct Data { int start,live,end,reach,damage,posture,stun,push,lunge; };
inline constexpr Data book[2][4]={
 {{7,4,13,147,67,15,18,7,2},{12,5,18,179,102,25,23,14,3},
  {21,6,26,199,176,57,30,28,2},{13,8,28,235,280,66,34,36,5}},
 {{5,3,10,153,50,12,16,6,3},{9,4,14,180,79,20,20,10,4},
  {16,5,21,200,128,40,25,22,3},{10,7,24,238,230,57,30,32,6}}
};
inline constexpr int limit=60*60;
inline constexpr int clamp(int a,int lo,int hi){return a<lo?lo:(a>hi?hi:a);}
inline constexpr int sign(int x){return (x>0)-(x<0);}
struct Fighter {
 int style=0,x=0,dir=1,hp=0,armor=100,flux=20,wins=0,rune=0;
 int age=0,lock=0,iframe=0,cool=0,regen=0,parryCD=0,velocity=0;
 int chain=0,link=0,buffer=0,walk=0;
 Act act=Act::Free;
 Move move=Empty, queued=Empty;
 bool touched=false, landed=false;
 int maxHP() const {return style?940:1160;}
 int speed() const {return style?5:4;}
 int powerCost() const {return rune==2?50:65;}
 bool ready() const {return act==Act::Free||act==Act::Guard;}
 bool swinging() const {return act==Act::Attack;}
 const Data& data() const {return book[style][move==Empty?0:move];}
 bool active() const {return swinging()&&age>=data().start&&age<data().start+data().live;}
 bool winding() const {return swinging()&&age<data().start;}
 bool recovery() const {return swinging()&&age>=data().start+data().live;}
 bool punishable() const {return recovery()||act==Act::Broken||act==Act::Recoil;}
 bool cancel(Move next) const {
   return swinging()&&landed&&move<next&&next!=Empty&&age>=data().start+2&&age<=data().start+9;
 }
 void gain(int amount){flux=clamp(flux+amount,0,100);}
 void state(Act a,int ticks=0){act=a;age=0;lock=ticks;walk=0;}
};
struct Stats {
 int hits=0,guards=0,breaks=0,parries=0,counters=0,supers=0,dodges=0,best=0;
 int damage=0,steps=0,attacks=0;
};
struct Game {
 Page page=Page::Title;
 Fighter f[2]{};
 Stats stat[2]{};
 int choice=0,temper=0,round=1,remaining=limit,freeze=0,clock=0,since=0;
 int winner=-1,fx=0,source=0,contact=0,aiWait=0,aiSteps=0;
 bool hard=true,practice=false,paused=false,rage=false,dummyBlock=false;
 Event event=Event::None;
 Mind mind=Mind::Stalk;
 unsigned aiHeld=0,history=0,seed=0x71ab;
 unsigned roll(){seed=1664525u*seed+1013904223u;return seed>>16;}
 int gap()const{return std::abs(f[1].x-f[0].x);}
 int reaction()const{return (hard?10:19)-(round-1)*2-(rage?3:0);}
 void to(Page p){page=p;since=0;paused=false;}
 void startRound(){
   for(int i=0;i<2;++i){
     int w=f[i].wins,r=f[i].rune;
     Fighter& a=f[i];a=Fighter{};a.style=choice^i;a.x=i?887:393;a.dir=i?-1:1;
     a.hp=a.maxHP();a.wins=w;a.rune=r;if(r==2)a.flux=40;
   }
   remaining=limit;freeze=fx=0;event=Event::None;rage=false;
   aiWait=aiSteps=0;aiHeld=0;mind=Mind::Stalk;to(Page::Fight);
 }
 void startMatch(){
   for(int i=0;i<2;++i){stat[i]={};f[i]={};}
   round=1;temper=0;winner=-1;seed=0x71ab;history=0;dummyBlock=false;startRound();
 }
 void finishRound(int who){
   winner=who; ++f[who].wins; f[1-who].state(Act::Down);
   temper=0;to(f[who].wins==2?Page::Result:Page::Forge);
 }
 unsigned cpu(){
   if(practice)return dummyBlock?Shield:0u;
   auto& a=f[1];auto& b=f[0];int d=gap();
   if(!a.ready()){mind=Mind::Recover;aiWait=0;return 0;}
   if(aiWait>0){--aiWait;return aiHeld;}
   auto pick=[&](Mind m,unsigned press,int ticks){
     mind=m;history|=1u<<int(m);aiWait=ticks-1;aiHeld=press&(Left|Right|Shield);return press;
   };
   const int delay=reaction();
   const unsigned approach=a.dir==1?Right:Left;
   int chance=int(roll()%100);
   if(b.swinging()&&!b.touched&&b.age>=delay/2&&d<b.data().reach+45&&chance<(hard?78:46)){
     if(b.move>=Crush&&!a.cool&&chance<40)return pick(Mind::Evade,Step|approach,delay);
     return pick(Mind::Brace,Shield,delay+6);
   }
   if(d>207)return pick(Mind::Stalk,approach,delay);
   if(b.punishable()||b.act==Act::Hurt)
     return pick(Mind::Punish,a.flux>=a.powerCost()?Special:(d<150?Light:Medium),delay);
   if(b.act==Act::Guard&&chance<78)return pick(Mind::Strike,Heavy,delay);
   if(chance<(rage?14:25))return pick(Mind::Brace,Shield,delay+7);
   if(a.flux>=a.powerCost()&&chance>47)return pick(Mind::Strike,Special,delay);
   if(d>166&&chance<55)return pick(Mind::Chase,approach,delay);
   return pick(Mind::Strike,chance>73?Heavy:(d<149&&chance<56?Light:Medium),delay);
 }
 static void decay(int& v){if(v>0)--v;}
 void drive(int i,unsigned bits){
   Fighter& a=f[i]; Stats& s=stat[i];
   ++a.age;a.walk=0;
   decay(a.cool);decay(a.iframe);decay(a.parryCD);decay(a.regen);
   if(a.link&&!--a.link)a.chain=0;
   if(a.buffer&&!--a.buffer)a.queued=Empty;
   if(a.lock&&!--a.lock){
     if(a.act==Act::Broken)a.armor=65;
     a.state(Act::Free);
   }
   if(a.swinging()&&a.age>=a.data().start+a.data().live+a.data().end)a.state(Act::Free);
   if(a.ready())a.dir=i?-1:1;
   if(!a.regen&&a.act==Act::Free&&remaining%4==0&&a.armor<100)++a.armor;
   a.x+=a.velocity;a.velocity-=sign(a.velocity)*clamp(std::abs(a.velocity),0,2);
   Move q=bits&Special?Nova:bits&Heavy?Crush:bits&Medium?Drive:bits&Light?Jab:Empty;
   if(q!=Empty){a.queued=q;a.buffer=7;}
   if(a.ready()&&(bits&Step)&&!a.cool){
     a.state(Act::Roll,18);a.iframe=10;a.cool=48;a.buffer=0;a.queued=Empty;++s.dodges;
     a.dir=(bits&Left)?-1:(bits&Right)?1:(i?1:-1);
   }
   if(a.act==Act::Roll){if(a.age<11)a.x+=a.dir*(a.style?12:10);return;}
   if(a.queued!=Empty&&(a.ready()||a.cancel(a.queued))){
     if(a.queued!=Nova||a.flux>=a.powerCost()){
       a.move=a.queued;a.state(Act::Attack);a.touched=a.landed=false;++s.attacks;
       if(a.move==Nova){a.gain(-a.powerCost());++s.supers;a.iframe=6;}
     }
     a.queued=Empty;a.buffer=0;
   }
   if(a.swinging()){if(a.winding())a.x+=a.data().lunge*a.dir;return;}
   if(!a.ready())return;
   if(bits&Shield){
     if(a.act!=Act::Guard){a.state(Act::Guard);if(!a.parryCD)a.parryCD=28;}
     return;
   }
   if(a.act!=Act::Free)a.state(Act::Free);
   a.walk=int(bool(bits&Right))-int(bool(bits&Left));a.x+=a.walk*a.speed();
   if(a.walk)++s.steps;
 }
 void separate(){
   f[0].x=clamp(f[0].x,105,1175);f[1].x=clamp(f[1].x,105,1175);
   if(f[1].x-f[0].x<110){
     f[0].x=clamp((f[0].x+f[1].x-110)/2,105,1065);f[1].x=f[0].x+110;
   }
 }
 bool connects(int i) const {
   auto& a=f[i];auto& b=f[1-i];
   return a.active()&&!a.touched&&!b.iframe&&gap()<=a.data().reach&&(b.x-a.x)*a.dir>0;
 }
 void impact(int i){
   Fighter& a=f[i];Fighter& b=f[1-i]; Stats& s=stat[i];Stats& t=stat[1-i];
   const Data& d=a.data();a.touched=true;source=i;contact=b.x-35*a.dir;fx=22;
   if(b.act==Act::Guard){
     b.regen=85;++t.guards;
     if(b.age<5&&b.parryCD>=24){
       ++t.parries;event=Event::Parry;freeze=7;b.gain(22);a.state(Act::Recoil,34);
       a.armor=clamp(a.armor-28,1,100);a.velocity=-3*a.dir;return;
     }
     b.armor=clamp(b.armor-d.posture-(a.rune==1?12:0),0,100);a.gain(9);b.gain(5);
     if(b.armor){
       event=Event::Block;freeze=3;b.velocity=3*a.dir;
       b.hp=clamp(b.hp-d.damage/16,1,b.maxHP());return;
     }
     event=Event::Break;++s.breaks;b.state(Act::Broken,55);b.velocity=0;freeze=9;
     b.hp=clamp(b.hp-d.damage/4,1,b.maxHP());return;
   }
   bool counter=b.punishable()||b.winding();
   int harm=d.damage*(counter?125:100)/100;
   if(a.chain)harm=harm*(a.chain>=2?72:87)/100;
   harm=clamp(harm,0,b.hp);s.damage+=harm;b.hp-=harm;
   if(b.act==Act::Broken)b.armor=65;
   b.state(Act::Hurt,d.stun);b.iframe=5;b.velocity=a.dir*(d.push+3)/4;
   b.chain=b.link=0;a.landed=true;++s.hits;
   if(counter)++s.counters;
   ++a.chain;a.link=d.stun+1;if(s.best<a.chain)s.best=a.chain;
   if(a.move!=Nova)a.gain(14+int(a.move)*4);
   b.gain(10);freeze=a.move==Nova?10:4+int(a.move);
   event=a.move==Nova?Event::Burst:counter?Event::Counter:Event::Strike;
 }
 void fight(unsigned p1,unsigned p2){
   if(freeze){--freeze;
     for(int i=0;i<2;++i){
       unsigned k=i?p2:p1;
       if(k&(Special|Heavy|Medium|Light)){
         f[i].queued=k&Special?Nova:k&Heavy?Crush:k&Medium?Drive:Jab;f[i].buffer=7;
       }
     }
     return;
   }
   decay(fx);drive(0,p1);drive(1,p2);separate();
   bool l=connects(0),r=connects(1);
   if(l&&r){
     int diff=int(f[0].move)-int(f[1].move);
     if(!diff){
       for(int i=0;i<2;++i){f[i].state(Act::Recoil,14);f[i].velocity=i?6:-6;}
       event=Event::Block;contact=(f[0].x+f[1].x)/2;fx=15;freeze=5;
     }else impact(diff>0?0:1);
   }else if(l||r)impact(l?0:1);
   if(f[1].hp*100<=f[1].maxHP()*38)rage=true;
   if(!practice)--remaining;
   if(!f[0].hp||!f[1].hp||!remaining){
     if(practice){startRound();return;}
     int margin=f[0].hp*f[1].maxHP()-f[1].hp*f[0].maxHP();
     finishRound(margin>0||(margin==0&&f[0].armor>f[1].armor)?0:1);
   }
 }
 void tick(unsigned key){
   ++clock;++since;
   if(key&Back){to(Page::Title);return;}
   if(page==Page::Title){
     if(key&(Confirm|Training)){practice=!!(key&Training);to(Page::Select);}
   }else if(page==Page::Select){
     if(key&Left)choice=0;
     if(key&Right)choice=1;
     if(key&Toggle)hard=!hard;
     if(key&Confirm)startMatch();
   }else if(page==Page::Forge){
     if(key&Left)temper=0;
     if(key&Right)temper=1;
     if(key&Confirm){f[0].rune=temper+1;f[1].rune=round%2+1;++round;startRound();}
   }else if(page==Page::Result){
     if(key&(Confirm|Reset))startMatch();
   }else{
     if(key&Reset){startMatch();return;}
     if(key&Pause)paused=!paused;
     if(paused)return;
     if(practice&&(key&Toggle))dummyBlock=!dummyBlock;
     unsigned other=freeze?0u:cpu();
     fight(key,other);
   }
 }
};
} // namespace sf
