import React,{useState,useEffect} from "react"
import {createRoot} from "react-dom/client"
const num=(x,k=2)=>x==null?'n/a':(Math.abs(x)<.5*10**(-k)?0:x).toLocaleString("en-US",{minimumFractionDigits:k,maximumFractionDigits:k})
const pct=(x,k=2)=>x==null?'n/a':num(x*100,k)+'%'
function Table({heads,rows}){
 return <div className="scroll"><table><thead><tr>{heads.map(h=><th key={h}>{h}</th>)}</tr></thead>
 <tbody>{rows.map((row,i)=><tr key={i}>{row.map((v,j)=><td key={j}>{v}</td>)}</tr>)}</tbody></table></div>
}
function Metrics({items}){
 return <div className="metrics">{items.map(([k,v])=><div key={k}><small>{k}</small><b>{v}</b></div>)}</div>
}
function App(){
 const [data,set]=useState(null),[note,msg]=useState("Loading"),[busy,lock]=useState(false)
 useEffect(()=>{fetch('/snapshot').then(r=>{if(!r.ok)throw Error();return r.json()}).then(d=>{set(d);msg('Ready')}).catch(()=>msg('Check the local setup and saved settings.'))},[])
 if(!data)return <main>{note}</main>
 const {result:r,inputs:v,revision}=data
 async function submit(e){
  e.preventDefault()
  const form=new FormData(e.currentTarget)
  const inputs=Object.fromEntries([...form].map(([k,val])=>[k,typeof v[k]==="number"?Number(val):val]))
  lock(true)
  try{
   const resp=await fetch(e.nativeEvent.submitter?.id==='save'?'/save':'/price',{method:'POST',headers:{'Content-Type':'application/json','X-Lab':'synthetic'},body:JSON.stringify({inputs,revision})})
   if(!resp.ok)throw Error(resp.status===409?'Newer settings exist. Reload.':'Check the input ranges and retry.')
   const next=await resp.json()
   set({...data,...next});msg('Calculated')
  }catch(err){msg(err.message)}finally{lock(false)}
 }
 const field=(k,label,min,max,step=1)=><label key={k}>{label}<input name={k} id={k} type="number" required min={min} max={max} step={step} defaultValue={v[k]}/></label>
 return <main><header><b>{title}</b><span>{subtitle}</span></header>
 <div className="grid"><section><h2>Scenario</h2>
 <form onSubmit={submit} onChange={()=>msg('Inputs changed · recalculate')}><fieldset disabled={busy}><div className="params">
 {controls.map(args=>field(...args))}
 </div><div className="row"><button>Calculate</button><button id="save">Save</button></div></fieldset></form>
 <div role="status">{busy?'Working…':note} · Saved revision {revision}</div>
 <p>{help}</p></section>
 <div><Results r={r} v={v}/></div></div></main>
}
createRoot(document.querySelector('#root')).render(<App/>)
const title="MicrostructureX",subtitle="18   /   Passive execution",help="Synthetic market orders only. Values are ticks per one-lot quote. Fees and impact are hundredths of a tick. Event rate uses simulated time.",controls=[['seed','Seed',0,99999],['events','Market orders',1000,500000],['excitation','Branching (%)',0,85],['depth','Lots ahead',1,100],['risk','Risk × 100',0,100],['impact','Impact × 100',0,20],['fee','Fee × 100',0,100]]
function Results({r,v}){
 const s=r.policy,b=r.base
 const [key,set]=useState(2)
 const all=[s,b].flatMap(x=>x.samples.map(p=>p[key])),hi=Math.max(...all,1),lo=Math.min(...all,0)
 function line(t,color){return <polyline fill="none" stroke={color} strokeWidth="2.5" points={t.samples.map(p=>(45+590*p[0]/r.seconds)+','+(16+180*(hi-p[key])/(hi-lo))).join(' ')}/>}
 return <><h1>Queue replay</h1>
 <Metrics items={[['Fills',num(s.fills,0)],['Final inventory',s.inventory],['Net ticks',num(s.pnl)]]}/>
 <section><div className="row">{['Mid move','Inventory','P&L'].map((k,i)=><button key={i} aria-pressed={key===i+1} onClick={()=>set(i+1)}>{k}</button>)}</div>
 <svg viewBox="0 0 660 230" role="img" aria-label="Comparison over simulated seconds">
 <text x="0" y="16" fill="currentColor">{num(hi,0)}</text><text x="0" y="200" fill="currentColor">{num(lo,0)}</text>
 <text x="485" y="223" fill="currentColor">{num(r.seconds,1)} seconds</text>
 {line(b,'#d68b39')}{line(s,'#159e9c')}</svg>
 <p>Teal · adaptive quotes　 Orange · symmetric benchmark</p>
 <Table heads={['Measure','Adaptive','Symmetric']} rows={Object.entries({fills:'Filled lots',spread:'Spread captured',fees:'Fees',shortfall:'Shortfall vs arrival',impact:'Mean signed impact',inventory:'Ending inventory',pnl:'Marked P&L'}).map(([k,label])=>[label,num(s[k]),num(b[k])])}/>
 </section><section><h2>Inventory risk</h2>
 <p>Every order contributes to these extremes, including events between chart samples. The starting P&L is zero.</p>
 <Table heads={['Measure','Adaptive','Symmetric']} rows={[
   ['Peak absolute lots',s.peak_inventory,b.peak_inventory],
   ['Worst drawdown (ticks)',num(s.drawdown),num(b.drawdown)],
   ['Peak → trough (s)',...[s,b].map(x=>x.drawdown?num(x.peak_time,4)+' → '+num(x.trough_time,4):'None')],
   ['Inventory P&L (ticks)',num(s.inventory_pnl),num(b.inventory_pnl)]
 ]}/>
 <p>Spread captured plus inventory P&L less fees equals marked P&L. Inventory includes each fill before its price move.</p>
 <a download="replay.json" href={'data:application/json;charset=utf-8,'+encodeURIComponent(JSON.stringify({inputs:v,result:r}))}>Export calculated replay</a>
 </section><section><h2>Market flow</h2>
 <p>{num(r.rate,1)} orders per simulated second · {num(s.imbalance,0)} net aggressive lots</p>
 <p>Inventory is marked at the final midpoint. Quotes reset their queue when prices change. See BENCHMARK.md for measured replay speed.</p></section></>
}
