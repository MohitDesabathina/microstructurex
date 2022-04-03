#include "flow.hpp"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/stl_bind.h>
namespace py=pybind11;
using namespace flow;
PYBIND11_MAKE_OPAQUE(Tape);
PYBIND11_MODULE(_flow,m) {
    py::class_<Tape>(m,"Tape")
        .def("duration",[](const Tape& t){return t.back().time;})
        .def("count",&Tape::size);
    m.def("generate",&generate);
    m.def("replay",[](const Tape& t,int depth,double risk,double impact,double fee){
        auto s=replay(t,depth,risk,impact,fee);
        py::dict d;
        d["inventory"]=s.inventory; d["fills"]=s.fills; d["pnl"]=s.pnl;
        d["fees"]=s.fees; d["spread"]=s.spread; d["mid"]=s.mid;
        d["imbalance"]=s.imbalance; d["impact"]=s.impact;
        d["cash"]=s.cash; d["shortfall"]=s.shortfall; d["samples"]=s.samples;
        d["drawdown"]=s.drawdown; d["peak_inventory"]=s.peak_inventory;
        d["peak_time"]=s.peak_time; d["trough_time"]=s.trough_time;
        d["inventory_pnl"]=s.inventory_pnl;
        return d;
    });
}
