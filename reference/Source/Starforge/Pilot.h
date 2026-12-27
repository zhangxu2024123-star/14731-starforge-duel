#pragma once
#include "Duel.h"
namespace sf {
// Reads only the visible fight state. Returns the same bit mask as the keyboard.
inline unsigned pilot(const Game& g,bool win,int policy=0){
 if(g.page==Page::Title)return g.since>=12?Confirm:0u;
 if(g.page==Page::Select)return g.since==2?(win?Right:Left):g.since>=14?Confirm:0u;
 if(g.page==Page::Forge)return g.since==2?Right:g.since>=18?Confirm:0u;
 if(g.page==Page::Result)return g.since>=20?Reset:0u;
 if(g.freeze)return 0u;
 const auto& a=g.f[0]; const auto& b=g.f[1];int d=g.gap();
 if(!win||policy==1)return Right|(g.since%22==0?Heavy:0u);
 if(policy==2)return Right|(g.since%10==0?Light:0u);
 if(policy==3)return Shield;
 if(a.cancel(Drive))return Medium;
 if(a.cancel(Crush))return a.flux>=a.powerCost()?Special:Heavy;
 if(!a.ready())return 0;
 if(b.swinging()&&!b.touched&&!b.recovery()&&d<b.data().reach+75){
   int until=b.data().start-b.age;
   if(until<=4)return Shield;
   if(until>book[a.style][0].start+2&&d<163)return Light;
   return 0;
 }
 if(b.act==Act::Guard&&b.age>3&&d<218)return Heavy;
 if(d>160)return Right;
 if(a.flux>=a.powerCost()&&(b.punishable()||b.act==Act::Hurt))return Special;
 return Light;
}
}
