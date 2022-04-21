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

