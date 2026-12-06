---
source_file: "docs/interactives/w07-brep-pipeline.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w07-brep-pipeline.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w07-brep-pipeline.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w07-brep-pipeline.html) · 81 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (81 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>B-rep pipeline race</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> .ctl{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:13px;color:var(--text-secondary);margin:8px 0}
> .ctl input[type=range]{flex:1}
> #run{font:inherit;font-size:13px;padding:5px 14px;border-radius:var(--radius);border:0.5px solid var(--border-strong);background:transparent;color:var(--text-primary);cursor:pointer}
> .lane{margin:10px 0 4px}
> .lh{display:flex;justify-content:space-between;font-size:13px;color:var(--text-secondary);margin-bottom:3px}
> .lh b{font-weight:500;color:var(--text-primary)}
> .track{position:relative;height:26px;border-radius:6px;background:var(--bg-neutral);overflow:hidden}
> .bar{position:absolute;top:3px;height:20px;transition:opacity .15s}
> .ph{position:absolute;top:0;bottom:0;width:2px;background:var(--text-primary);opacity:.6}
> .win{color:var(--text-success)!important}
> #status{font-size:13px;color:var(--text-secondary);min-height:22px;margin-top:4px}
> #status b{font-weight:500;color:var(--text-primary)}
> </style>
> <h2 class="sr-only">Interactive timeline of a B-rep kernel drilling holes into a plate, tessellating it and rendering it, comparing all-CPU, the usual CPU kernel plus GPU raster, and pushing the kernel onto the GPU.</h2>
> <svg id="plate" viewBox="0 0 680 200" width="100%" style="display:block"></svg>
> <div id="status"></div>
> <div class="ctl"><span style="min-width:120px">Holes to drill</span><input type="range" id="n" min="1" max="40" step="1" value="12"><span id="nv" style="min-width:30px"></span></div>
> <div class="ctl"><span style="min-width:120px">Faces already in part</span><input type="range" id="f" min="0" max="1" step="0.01" value="0.3"><span id="fv" style="min-width:48px"></span></div>
> <div class="ctl"><button id="run">Run again</button></div>
> <div id="lanes"></div>
> <div style="display:flex;gap:14px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:10px">
> <span><span style="display:inline-block;width:12px;height:12px;background:#F0997B;vertical-align:middle;border-radius:2px"></span> intersect surfaces (per hole)</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#993C1D;vertical-align:middle;border-radius:2px"></span> split, sew, validate topology</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#888780;vertical-align:middle;border-radius:2px"></span> copy CPU ↔ GPU</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#7F77DD;vertical-align:middle;border-radius:2px"></span> tessellate faces</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#1D9E75;vertical-align:middle;border-radius:2px"></span> rasterize triangles</span>
> <span>Illustrative model, not measured.</span>
> </div>
> <script>
> const COL={int:'#F0997B',sew:'#993C1D',cp:'#888780',tes:'#7F77DD',ras:'#1D9E75'};
> const st={n:12,f:0.3};
> const F0=()=>Math.max(6,Math.round(Math.pow(10,Math.log10(6)+st.f*(Math.log10(5000)-Math.log10(6)))));
> const fmt=us=>us<1000?Math.round(us)+' µs':(us/1000).toFixed(us<10000?2:1)+' ms';
> function build(){
>  const N=st.n,f0=F0(),L={A:[],B:[],C:[]},holes=[];let tA=0,tB=0,tC=0;
>  for(let i=0;i<N;i++){const F=f0+2*i,k=Math.min(30,Math.round(4+Math.log2(F)));
>   const ic=Math.ceil(k/6)*40,sew=120+6*Math.log2(F);
>   L.A.push({t:tA,d:ic,c:'int'},{t:tA+ic,d:sew,c:'sew'});tA+=ic+sew;
>   L.B.push({t:tB,d:ic,c:'int'},{t:tB+ic,d:sew,c:'sew'});holes.push({done:tB+ic+sew,start:tB,k,F});tB+=ic+sew;
>   L.C.push({t:tC,d:25,c:'cp'},{t:tC+25,d:260,c:'int'},{t:tC+285,d:25,c:'cp'},{t:tC+310,d:sew,c:'sew'});tC+=310+sew;}
>  const Fe=f0+2*N,T=Fe*48+N*64;
>  const tesC=Fe*30/6,tesG=30+90+Fe*0.02,up=T*0.003,rasC=4000+T*0.04,rasG=300+T*0.0004;
>  const bA=tA;L.A.push({t:tA,d:tesC,c:'tes'});tA+=tesC;L.A.push({t:tA,d:rasC,c:'ras'});tA+=rasC;
>  const bB=tB;L.B.push({t:tB,d:tesC,c:'tes'});const tesDoneB=tB+tesC;tB+=tesC;L.B.push({t:tB,d:Math.max(up,1),c:'cp'});tB+=up;L.B.push({t:tB,d:rasG,c:'ras'});tB+=rasG;
>  const bC=tC;L.C.push({t:tC,d:tesG,c:'tes'});tC+=tesG;L.C.push({t:tC,d:rasG,c:'ras'});tC+=rasG;
>  return {L,T:{A:tA,B:tB,C:tC},bool:{A:bA,B:bB,C:bC},holes,tesDoneB,f0,Fe,tris:T};}
> const NAMES={A:['All on CPU','kernel and software rendering on the CPU'],B:['The usual split','kernel on CPU, GPU only rasterizes'],C:['Kernel pushed onto the GPU','booleans and tessellation on GPU']};
> let M,raf,t0,dur=6000;
> function lanesHTML(){const mx=Math.max(M.T.A,M.T.B,M.T.C),best=['A','B','C'].reduce((a,b)=>M.T[b]<M.T[a]?b:a);
>  document.getElementById('lanes').innerHTML=['A','B','C'].map(k=>`<div class="lane"><div class="lh"><span><b>${NAMES[k][0]}</b> · ${NAMES[k][1]}</span><span class="${k===best?'win':''}" id="tt${k}"></span></div><div class="track" id="tr${k}">${M.L[k].map(s=>`<div class="bar" data-t="${s.t}" style="left:${s.t/mx*100}%;width:${Math.max(s.d/mx*100,0.15)}%;background:${COL[s.c]}"></div>`).join('')}<di …
>  ['A','B','C'].forEach(k=>{document.getElementById('tt'+k).innerHTML=`total ${fmt(M.T[k])} · booleans ${Math.round(M.bool[k]/M.T[k]*100)}%`;});return mx;}
> function holePos(i){const c=i%10,r=Math.floor(i/10);return [85+c*57,50+r*36];}
> function drawPlate(now){const N=st.n;let s='';
>  const tes=now>=M.tesDoneB,ras=now>=M.T.B;
>  s+=`<rect x="40" y="20" width="600" height="160" rx="4" fill="${ras?'#5DCAA5':'var(--bg-neutral)'}" fill-opacity="${ras?0.55:1}" stroke="#7F77DD" stroke-width="1.5"/>`;
>  if(tes){for(let x=40;x<640;x+=40)s+=`<line x1="${x}" y1="20" x2="${Math.min(x+40,640)}" y2="180" stroke="#7F77DD" stroke-width="0.5" opacity=".6"/><line x1="${x}" y1="20" x2="${x}" y2="180" stroke="#7F77DD" stroke-width="0.5" opacity=".35"/>`;}
>  for(let i=0;i<N;i++){const [x,y]=holePos(i),h=M.holes[i];
>   if(now>=h.done){s+=`<circle cx="${x}" cy="${y}" r="11" fill="var(--surface-2)" stroke="#D85A30" stroke-width="1.5"/>`;
>    if(tes)for(let a=0;a<8;a++){const an=a*Math.PI/4;s+=`<line x1="${x+11*Math.cos(an)}" y1="${y+11*Math.sin(an)}" x2="${x+19*Math.cos(an)}" y2="${y+19*Math.sin(an)}" stroke="#7F77DD" stroke-width="0.5"/>`;}}
>   else if(now>=h.start)s+=`<circle cx="${x}" cy="${y}" r="11" fill="#EF9F27" fill-opacity=".35" stroke="#EF9F27" stroke-width="1.5" stroke-dasharray="3 3"/>`;
>   else s+=`<circle cx="${x}" cy="${y}" r="11" fill="none" stroke="var(--border-strong)" stroke-width="0.5" stroke-dasharray="2 3"/>`;}
>  document.getElementById('plate').innerHTML=s;
>  let msg;const cur=M.holes.findIndex(h=>now>=h.start&&now<h.done);
>  if(cur>=0){const h=M.holes[cur];msg=`<b>Hole ${cur+1} of ${N}</b> · intersect cylinder with ${h.k} candidate faces → split faces → sew → validate. Hole ${cur+2<=N?cur+2:'—'} can't start until this one is finished: it cuts the result of this one.`;}
>  else if(now<M.tesDoneB)msg=`<b>Tessellating ${M.Fe.toLocaleString()} faces</b> into triangles. Faces are independent, so this part runs in parallel.`;
>  else if(now<M.T.B)msg=`<b>Copying ${M.tris.toLocaleString()} triangles to the GPU and drawing them.</b>`;
>  else msg=`<b>Done</b> (timeline of the usual split shown on the plate).`;
>  document.getElementById('status').innerHTML=msg;}
> function frame(ts){const mx=Math.max(M.T.A,M.T.B,M.T.C),now=Math.min(1,(ts-t0)/dur)*mx;
>  ['A','B','C'].forEach(k=>{document.getElementById('ph'+k).style.left=Math.min(now/mx*100,99.7)+'%';document.querySelectorAll('#tr'+k+' .bar').forEach(b=>{b.style.opacity=(+b.dataset.t<=now)?1:.3;});});
>  drawPlate(now);if(ts-t0<dur)raf=requestAnimationFrame(frame);}
> function run(){M=build();document.getElementById('nv').textContent=st.n;document.getElementById('fv').textContent=M.f0.toLocaleString();lanesHTML();cancelAnimationFrame(raf);t0=performance.now();raf=requestAnimationFrame(frame);}
> document.getElementById('n').addEventListener('input',e=>{st.n=+e.target.value;run();});
> document.getElementById('f').addEventListener('input',e=>{st.f=+e.target.value;run();});
> document.getElementById('run').addEventListener('click',run);
> run();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips: with [[interactivesw06-cpu-gpu-fields.html]], [[interactivesw08-brep-vs-field.html]], [[interactivesw09-gpu-generations.html]], [[interactivesw10-two-chip-race.html]]
<!-- context:end -->

## Connections
- [[Each hole cuts the result of the one before, so B-rep Booleans run one after another]] - `references` [EXTRACTED]
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Moving a B-rep kernel onto the GPU does not shorten the chain of Booleans and adds copies]] - `references` [EXTRACTED]
- [[Part two CPU versus GPU (w06 to w10)]] - `references` [EXTRACTED]
- [[Three timelines for drilling holes, tessellating and drawing all on CPU, the usual split, and the kernel pushed onto the GPU]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[imgbrep-pipeline.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages