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

}
