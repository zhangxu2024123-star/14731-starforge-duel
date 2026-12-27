#include "Pilot.h"
#include <cstdio>
int main(){
 for(int level=0;level<2;++level)for(int style=0;style<2;++style)for(int policy=0;policy<4;++policy){
  sf::Game g;g.choice=style;g.hard=level!=0;g.startMatch();
  int wins=0;
  for(int run=0;run<16;++run){
   g.startMatch();g.seed+=run*101;
   for(int i=0;i<20000&&g.page!=sf::Page::Result;++i)g.tick(sf::pilot(g,true,policy));
   if(g.page!=sf::Page::Result)return 2;
   if(g.winner==0)++wins;
   if(!run){
    auto s=g.stat[0];
    printf("level=%d style=%d policy=%d score=%d:%d ticks=%d hits=%d guards=%d parries=%d breaks=%d counters=%d supers=%d best=%d hp=%d cpu=%d history=%u ",
     level,style,policy,g.f[0].wins,g.f[1].wins,g.clock,s.hits,s.guards,s.parries,s.breaks,s.counters,s.supers,s.best,g.f[0].hp,g.f[1].hp,g.history);
   }
  }
  printf("wins=%d/16\n",wins);
 }
}
