#include "flow.hpp"
using namespace flow;
int main(){
    Tape events{{1,1,3},{2,1,1}};
    if(replay({events[0]},3,0,0,0).fills!=0) return 1;
    auto a=replay(events,3,0,0,.25);
    if(a.inventory!=-1 || a.fills!=1 || a.pnl!=.75 || a.shortfall!=-.75) return 2;
    if(quotes(10000,20,.2,1).bid>=quotes(10000,0,.2,1).bid) return 3;
    auto e=generate(18,50000,.6);
    if(e.back().time>=generate(18,50000,0).back().time*.6) return 4;
    for(size_t i=1;i<e.size();++i) if(e[i].time<=e[i-1].time) return 5;
    auto loss=replay({{1,1,4},{2,1,1}},3,0,.5,.25);
    if(loss.drawdown!=.75 || loss.peak_time!=0 || loss.trough_time!=2 ||
       loss.inventory_pnl!=-1.5 || loss.peak_inventory!=1 || a.drawdown!=0) return 7;
    try{replay({events[1],events[0]},1,0,0,0);return 6;}
    catch(const std::invalid_argument&){return 0;}
}
