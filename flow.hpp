#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <random>
#include <vector>

namespace flow {
struct Event { double time; int sign; int size; };
using Tape=std::vector<Event>;

inline Tape generate(unsigned seed,int count,double branch) {
    if(count<1 || count>2000000 || !(branch>=0 && branch<.95))
        throw std::invalid_argument("Invalid simulation");
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> uniform(0,1);
    Tape events;
    events.reserve(count);
    double buy=0,sell=0,t=0;
    // Two independent exponential Hawkes streams, base intensity 20 per side.
    while(events.size()<static_cast<size_t>(count)){
        double bound=40+buy+sell;
        double dt=-std::log(std::max(1e-15,1-uniform(gen)))/bound;
        double decay=std::exp(-12*dt);
        t+=std::max(dt,1e-10);
        buy*=decay; sell*=decay;
        double draw=uniform(gen)*bound;
        if(draw>=40+buy+sell) continue;
        bool up=draw<20+buy;
        (up?buy:sell)+=12*branch;
        events.push_back({t,up?1:-1,1+int(gen()%8)});
    }
    return events;
}

struct Book {
    int bid,ask;
};
inline Book quotes(double mid,int inv,double risk,double horizon){
    if(risk==0) return {int(std::floor(mid-1)),int(std::ceil(mid+1))};
    double center=mid-inv*risk*horizon;
    double half=.5*risk*horizon+std::log1p(risk)/risk;
    return {std::min(int(std::floor(mid))-1,int(std::floor(center-half))),
            std::max(int(std::ceil(mid))+1,int(std::ceil(center+half)))};
}

struct Stats {
    int inventory=0,fills=0;
    int peak_inventory=0;
    double drawdown=0,peak_time=0,trough_time=0,inventory_pnl=0;
    long long imbalance=0;
    double cash=0,mid=10000,fees=0,spread=0,shortfall=0,impact=0,pnl=0;
    std::vector<std::array<double,4>> samples;
};

inline Stats replay(const Tape& tape,int depth,double risk,double impact,double fee){
    if(tape.empty() || depth<1 || depth>500 || !(risk>=0 && risk<=1) ||
       !(impact>=0 && impact<=.5) || !(fee>=0 && fee<=1))
        throw std::invalid_argument("Invalid replay");
    Stats s;
    Book last={0,0};
    int aheadBuy=depth,aheadSell=depth;
    size_t stride=std::max<size_t>(1,tape.size()/100);
    double previous=0;
    double high=0,high_time=0;
    s.samples.reserve(tape.size()/stride+1);
    for(size_t i=0;i<tape.size();++i) {
        auto [t,sign,size]=tape[i];
        if(!std::isfinite(t)|| t<=previous || (sign!=1 && sign!=-1) || size<1 || size>10000)
            throw std::invalid_argument("Invalid event");
        previous=t;
        Book q=quotes(s.mid,s.inventory,risk,std::max(0.,1.-std::fmod(t,10.)/10.));
        if(last.bid!=q.bid) aheadBuy=depth;
        if(last.ask!=q.ask) aheadSell=depth;
        last=q;
        int& ahead=sign>0?aheadSell:aheadBuy;
        int price=sign>0?q.ask:q.bid;
        double distance=sign*(price-s.mid);
        if(distance<=1.5){
            if(size>ahead) {
                s.fills++;
                s.inventory-=sign;
                s.cash+=sign*price-fee;
                s.fees+=fee;
                s.shortfall+=-sign*(price-10000)+fee;
                s.spread+=distance;
                ahead=depth;
            } else ahead-=size;
        }
        s.imbalance+=sign*size;
        double move=impact*sign*std::sqrt(size);
        s.mid+=move;
        s.impact+=sign*move;
        s.pnl=s.cash+s.inventory*s.mid;
        // The fill occurs before this event's price move.
        s.inventory_pnl+=s.inventory*move;
        s.peak_inventory=std::max(s.peak_inventory,std::abs(s.inventory));
        if(s.pnl>high){ high=s.pnl; high_time=t; }
        if(high-s.pnl>s.drawdown){
            s.drawdown=high-s.pnl;
            s.peak_time=high_time;
            s.trough_time=t;
        }
        if((i+1)%stride==0 || i+1==tape.size())
            s.samples.push_back({t,s.mid-10000,double(s.inventory),s.pnl});
    }
    s.impact/=tape.size();
    return s;
}
}
