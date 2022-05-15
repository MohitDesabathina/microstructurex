import pytest
from engine import *

def test_replay():
    r=analyze()
    assert r==analyze()
    for s in [r['policy'],r['base']]:
        assert s['pnl']==pytest.approx(s['spread']-s['fees']+s['inventory_pnl'],abs=1e-6)
        high=0
        for _,_,position,pnl in s['samples']:
            high=max(high,pnl)
            assert abs(position)<=s['peak_inventory']
            assert high-pnl<=s['drawdown']+1e-8
        assert 0<=s['peak_time']<=s['trough_time']<=r['seconds']
        assert s['fills']>0
        assert s['pnl']==pytest.approx(s['cash']+s['inventory']*s['mid'])
        assert s['fees']==pytest.approx(.05*s['fills'])
        assert s['shortfall']==pytest.approx(-(s['cash']+s['inventory']*10000))
    assert analyze(impact=6)['policy']['impact']==pytest.approx(2*r['policy']['impact'])
    assert analyze(risk=0)['policy']==r['base']

def test_invalid():
    for opts in [dict(events=0),dict(depth=-1),dict(excitation=100),dict(fee=-1)]:
        with pytest.raises(ValueError):
            analyze(**opts)

def test_feed():
    m=['1,1,5,10,101,-1','2,4,5,5,101,-1']
    b=['101,10,99,6','101,5,99,6']
    assert lobster(m,b)==dict(rows=2,ofi=5,signed_executions=5)
    for x,y in [([],[]),(m,b[:1]),(m[::-1],b),(m,['99,1,101,1']*2),(['bad'],b)]:
        with pytest.raises(ValueError):
            lobster(x,y)
