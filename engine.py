import csv,itertools,sys
from pathlib import Path
import numpy as np
sys.path.insert(0,str(Path(__file__).resolve().parent/'.runtime/native'))
import _flow as core

def analyze(seed=18,events=50000,excitation=55,depth=8,risk=15,impact=3,fee=5):
    tape=core.generate(seed,events,excitation/100)
    def run(gamma):
        return core.replay(tape,depth,gamma,impact/100,fee/100)
    return dict(policy=run(risk/100),base=run(0),seconds=tape.duration(),rate=events/tape.duration())

def lobster(messages,books):
    # Paired LOBSTER files, integer price units. No raw rows retained.
    count=ofi=trades=0
    last=-1.
    prev=None
    columns=None
    for m,b in itertools.zip_longest(csv.reader(messages,strict=True),csv.reader(books,strict=True)):
        if not m or not b or len(m)!=6 or len(b)%4 or len(b)>200:
            raise ValueError
        if columns is None:
            columns=len(b)
        t=float(m[0])
        kind,oid,size,price,side=map(int,m[1:])
        if len(b)!=columns or not 0<=t<=86400 or t<last or kind not in range(1,6) or oid<0 or size<=0 or price<=0 or side not in [-1,1]:
            raise ValueError
        levels=list(map(int,b))
        a,u,d,v=levels[:4]
        if not a>d>0 or min(u,v)<=0:
            raise ValueError
        if prev:
            A,U,D,V=prev
            ofi+=(d>=D)*v-(d<=D)*V-(a<=A)*u+(a>=A)*U
        if kind in (4,5):
            trades-=side*size
        count+=1
        last=t
        prev=a,u,d,v
    if not count:
        raise ValueError
    return dict(rows=count,ofi=ofi,signed_executions=trades)

if __name__=='__main__':
    if len(sys.argv)!=3:
        sys.exit("Pass messages.csv and orderbook.csv")
    try:
        with open(sys.argv[1],encoding='utf-8-sig') as messages, open(sys.argv[2],encoding='utf-8-sig') as books:
            print(lobster(messages,books))
    except (ValueError,OSError,csv.Error):
        sys.exit("Check paired LOBSTER data and supported event types.")
