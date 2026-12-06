---
source_file: "docs/interactives/w08-brep-vs-field.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w08-brep-vs-field.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w08-brep-vs-field.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w08-brep-vs-field.html) · 104 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (104 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>B-rep on CPU vs field on GPU</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> .ctl{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:13px;color:var(--text-secondary);margin:8px 0}
> .ctl input[type=range]{flex:1}
> .seg button{font:inherit;font-size:13px;padding:4px 10px;border:0.5px solid var(--border-strong);background:transparent;color:var(--text-secondary);cursor:pointer;margin:0}
> .seg button:first-child{border-radius:var(--radius) 0 0 var(--radius)}
> .seg button:last-child{border-radius:0 var(--radius) var(--radius) 0}
> .seg button+button{border-left:none}
> .seg button.on{background:var(--bg-accent);color:var(--text-accent)}
> #run{font:inherit;font-size:13px;padding:5px 14px;border-radius:var(--radius);border:0.5px solid var(--border-strong);background:transparent;color:var(--text-primary);cursor:pointer}
> .row{display:flex;flex-wrap:wrap;gap:16px;padding:.25rem 0}
> .pane{flex:1 1 300px;border:0.5px solid var(--border);border-radius:12px;padding:12px;min-width:0}
> .pane h3{margin:0 0 2px;font-size:16px}
> .sub{font-size:13px;color:var(--text-secondary);margin:0 0 6px}
> .stat{font-size:13px;color:var(--text-secondary);min-height:40px;line-height:1.6;margin-top:6px}
> .stat b{font-weight:500;color:var(--text-primary)}
> .lane{margin:10px 0 4px}
> .lh{display:flex;justify-content:space-between;font-size:13px;color:var(--text-secondary);margin-bottom:3px;flex-wrap:wrap;gap:6px}
> .lh b{font-weight:500;color:var(--text-primary)}
> .track{position:relative;height:26px;border-radius:6px;background:var(--bg-neutral);overflow:hidden}
> .bar{position:absolute;top:3px;height:20px}
> .ph{position:absolute;top:0;bottom:0;width:2px;background:var(--text-primary);opacity:.6}
> #verdict{font-size:14px;color:var(--text-primary);margin:8px 0 2px;line-height:1.6}
> #verdict span{color:var(--text-secondary);font-size:13px}
> </style>
> <h2 class="sr-only">Interactive race between a B-rep kernel on the CPU and a distance field on the GPU for four jobs on a plate with holes: building the part, editing every hole, measuring a million scan points, and redrawing one frame.</h2>
> <div class="ctl"><span style="min-width:90px">Job</span><span class="seg" id="task"><button data-v="make" class="on">Build the part</button><button data-v="edit">Edit every hole</button><button data-v="insp">Measure 1M scan points</button><button data-v="frame">Redraw one frame</button></span></div>
> <div class="ctl"><span style="min-width:90px">Holes</span><input type="range" id="n" min="1" max="40" step="1" value="12"><span id="nv" style="min-width:24px"></span><button id="run">Run again</button></div>
> <div id="verdict"></div>
> <div class="row">
> <div class="pane"><h3>B-rep kernel on CPU</h3><p class="sub">Faces, edges, topology · GPU only draws triangles</p><svg id="pb" viewBox="0 0 320 140" width="100%" style="display:block"></svg><div class="stat" id="sb"></div></div>
> <div class="pane"><h3>Field on GPU</h3><p class="sub" id="fsub">f = max( box, −hole₁, …, −holeₙ )</p><svg id="pf" viewBox="0 0 320 140" width="100%" style="display:block"></svg><div class="stat" id="sf"></div></div>
> </div>
> <div id="lanes"></div>
> <div style="display:flex;gap:14px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:10px">
> <span><span style="display:inline-block;width:12px;height:12px;background:#F0997B;vertical-align:middle;border-radius:2px"></span> CPU geometry math</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#993C1D;vertical-align:middle;border-radius:2px"></span> split, sew, validate topology</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#7F77DD;vertical-align:middle;border-radius:2px"></span> tessellate</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#D4537E;vertical-align:middle;border-radius:2px"></span> edit field graph, compile tape</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#888780;vertical-align:middle;border-radius:2px"></span> copy CPU ↔ GPU</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#1D9E75;vertical-align:middle;border-radius:2px"></span> GPU work</span>
> <span>Illustrative model from i7-8700K and GTX 1080 peak specs, not measured. Shared time scale.</span>
> </div>
> <script>
> const COL={int:'#F0997B',sew:'#993C1D',tes:'#7F77DD',tape:'#D4537E',cp:'#888780',gpu:'#1D9E75'};
> const st={task:'make',n:12};
> const fmt=us=>us<1000?(us<10?us.toFixed(1):Math.round(us))+' µs':us<1e6?(us/1000).toFixed(us<1e4?2:1)+' ms':(us/1e6).toFixed(2)+' s';
> const GPU=8.9e12*0.4,PIX=2.07e6,STEPS=40;
> function build(){const N=st.n,t=st.task,Fe=6+2*N,T=Fe*48+N*64;const B=[],F=[],holes=[];let tb=0,tf=0,tesDone=0;
>  const renderF=PIX*STEPS*30*(1+Math.log2(N+1))/GPU*1e6, rasB=300+T*0.0004;
>  if(t==='make'||t==='edit'){
>   for(let i=0;i<N;i++){const Fi=6+2*i,k=Math.min(30,Math.round(4+Math.log2(Fi))),ic=Math.ceil(k/6)*40,sew=120+6*Math.log2(Fi);
>    holes.push({s:tb,e:tb+ic+sew,k});B.push({t:tb,d:ic,c:'int'},{t:tb+ic,d:sew,c:'sew'});tb+=ic+sew;}
>   const tes=Fe*30/6;B.push({t:tb,d:tes,c:'tes'});tb+=tes;tesDone=tb;const up=T*0.003;B.push({t:tb,d:up,c:'cp'});tb+=up;B.push({t:tb,d:rasB,c:'gpu',draw:1});tb+=rasB;
>   const ed=(t==='make'?2:1)*N+20;F.push({t:0,d:ed,c:'tape'});tf=ed;F.push({t:tf,d:10,c:'cp'});tf+=10;F.push({t:tf,d:renderF,c:'gpu',draw:1});tf+=renderF;}
>  else if(t==='insp'){const d=1e6*3/6;B.push({t:0,d,c:'int',pts:1});tb=d;
>   const fl=30*(1+4*Math.log2(Fe)),ev=1e6*fl/GPU*1e6;F.push({t:0,d:1000,c:'cp'});F.push({t:1000,d:ev,c:'gpu',pts:1});F.push({t:1000+ev,d:667,c:'cp'});tf=1667+ev;}
>  else{B.push({t:0,d:rasB,c:'gpu',draw:1});tb=rasB;F.push({t:0,d:renderF,c:'gpu',draw:1});tf=renderF;}
>  return {B,F,TB:tb,TF:tf,holes,tesDone,Fe,T,renderF,rasB};}
> let M,raf,t0,dur=6000;
> const PTS=Array.from({length:160},(_,i)=>{const a=Math.sin(i*12.9898)*43758.5453,b=Math.sin(i*78.233)*12345.678;return [14+(a-Math.floor(a))*292,14+(b-Math.floor(b))*112];});
> function hp(i){return [28+(i%10)*29,30+Math.floor(i/10)*27];}
> function prog(seg,now){if(!seg)return 1;return Math.max(0,Math.min(1,(now-seg.t)/seg.d));}
> function plate(id,opts){const N=st.n;let s='';const r=st.task==='edit'?10:8;
>  s+=`<defs><clipPath id="cl${id}"><rect x="10" y="10" width="${300*opts.fill}" height="120"/></clipPath></defs>`;
>  s+=`<rect x="10" y="10" width="300" height="120" rx="3" fill="var(--bg-neutral)" stroke="${id==='b'?'#7F77DD':'var(--border-strong)'}" stroke-width="${id==='b'?1.2:0.5}"/>`;
>  if(opts.fill>0){s+=`<g clip-path="url(#cl${id})"><rect x="10" y="10" width="300" height="120" rx="3" fill="#5DCAA5" fill-opacity=".6"/>`;for(let i=0;i<N;i++){if(!opts.hole(i))continue;const [x,y]=hp(i);s+=`<circle cx="${x}" cy="${y}" r="${r}" fill="var(--surface-2)"/>`;}s+='</g>';}
>  if(opts.mesh){for(let x=10;x<310;x+=30)s+=`<line x1="${x}" y1="10" x2="${Math.min(x+30,310)}" y2="130" stroke="#7F77DD" stroke-width="0.5" opacity=".5"/>`;}
>  for(let i=0;i<N;i++){const [x,y]=hp(i),h=opts.hole(i);
>   if(h===true)s+=`<circle cx="${x}" cy="${y}" r="${r}" fill="${opts.fill>0?'none':'var(--surface-2)'}" stroke="${id==='b'?'#D85A30':'var(--border-strong)'}" stroke-width="${id==='b'?1.2:0.5}"/>`;
>   else if(h==='busy')s+=`<circle cx="${x}" cy="${y}" r="${r}" fill="#EF9F27" fill-opacity=".35" stroke="#EF9F27" stroke-width="1.2" stroke-dasharray="3 2"/>`;
>   else s+=`<circle cx="${x}" cy="${y}" r="${r}" fill="none" stroke="var(--border-strong)" stroke-width="0.5" stroke-dasharray="2 3"/>`;}
>  if(opts.pts!=null){const k=Math.floor(opts.pts*PTS.length);PTS.forEach((p,i)=>{s+=`<circle cx="${p[0]}" cy="${p[1]}" r="2.2" fill="${i<k?'#EF9F27':'var(--border-strong)'}" opacity="${i<k?1:.6}"/>`;});}
>  document.getElementById('p'+id).innerHTML=s;}
> function frame(ts){const mx=Math.max(M.TB,M.TF),now=Math.min(1,(ts-t0)/dur)*mx,t=st.task;
>  ['B','F'].forEach(k=>{document.getElementById('ph'+k).style.left=Math.min(now/mx*100,99.6)+'%';document.querySelectorAll('#tr'+k+' .bar').forEach(b=>{b.style.opacity=(+b.dataset.t<=now)?1:.3;});});
>  const bd=M.B.find(s=>s.draw),fd=M.F.find(s=>s.draw),bp=M.B.find(s=>s.pts),fp=M.F.find(s=>s.pts);
>  if(t==='make'||t==='edit'){
>   plate('b',{fill:bd?prog(bd,now):0,mesh:now>=M.tesDone,hole:i=>{const h=M.holes[i];return now>=h.e?true:now>=h.s?'busy':false;}});
>   const tapeDone=now>=M.F[0].d;plate('f',{fill:fd?prog(fd,now):0,hole:()=>tapeDone?true:'busy'});
>   const cur=M.holes.findIndex(h=>now>=h.s&&now<h.e);
>   document.getElementById('sb').innerHTML=cur>=0?`<b>${t==='edit'?'Regenerating':'Drilling'} hole ${cur+1} of ${st.n}</b><br>Intersect ${M.holes[cur].k} faces, split, sew. Each hole cuts the result of the last.`:now<M.tesDone?`<b>Tessellating ${M.Fe} faces</b>`:now<M.TB?`<b>Drawing ${M.T.toLocaleString()} triangles</b>`:`<b>Done in ${fmt(M.TB)}</b>`;
>   document.getElementById('sf').innerHTML=!tapeDone?`<b>${t==='edit'?'Changing '+st.n+' radius numbers':'Appending '+st.n+' hole leaves'}</b>`:now<M.TF?`<b>Ray-marching 1080p</b> · every pixel independent`:`<b>Done in ${fmt(M.TF)}</b><br>No topology to rebuild: ${t==='edit'?'each edit is one number':'a boolean is one more max()'}.`;}
>  else if(t==='insp'){const all=()=>true;
>   plate('b',{fill:1,hole:all,pts:prog(bp,now)});plate('f',{fill:1,hole:all,pts:prog(fp,now)});
>   document.getElementById('sb').innerHTML=now<M.TB?`<b>Closest point for each scan point</b><br>6 cores, about 3 µs each`:`<b>Done in ${fmt(M.TB)}</b>`;
>   document.getElementById('sf').innerHTML=now<1000?`<b>Uploading 1M points</b>`:now<M.TF?`<b>Evaluating f at 1M points</b> in one batch`:`<b>Done in ${fmt(M.TF)}</b><br>Mostly copy time: the math itself is tiny.`;}
>  else{const all=()=>true;plate('b',{fill:prog(bd,now),mesh:true,hole:all});plate('f',{fill:prog(fd,now),hole:all});
>   document.getElementById('sb').innerHTML=now<M.TB?`<b>Rasterizing cached triangles</b>`:`<b>Done in ${fmt(M.TB)}</b><br>Triangles were made once, drawing them is cheap.`;
>   document.getElementById('sf').innerHTML=now<M.TF?`<b>Ray-marching every pixel again</b>`:`<b>Done in ${fmt(M.TF)}</b><br>No triangles to reuse: each frame re-evaluates the field.`;}
>  if(ts-t0<dur)raf=requestAnimationFrame(frame);}
> const WHY={make:'Booleans in a B-rep are a chain of topology edits; in a field each hole is one more leaf.',edit:'A B-rep regenerates the whole feature chain; the field changes numbers in its tape and redraws.',insp:'Every scan point is an independent query, the shape of work a GPU is built for.',frame:'For simply redrawing, cached triangles beat re-evaluating a field. fieldgeom plans a brick cach …
> function run(){M=build();document.getElementById('nv').textContent=st.n;const mx=Math.max(M.TB,M.TF);
>  document.getElementById('fsub').textContent=`f = max( box, −hole₁, …, −hole${String(st.n).split('').map(d=>'₀₁₂₃₄₅₆₇₈₉'[d]).join('')} )`;
>  const r=M.TB/M.TF;document.getElementById('verdict').innerHTML=(r>=1?`Field on GPU is <b style="font-weight:500">${r.toFixed(r<10?1:0)}× faster</b>`:`B-rep is <b style="font-weight:500">${(1/r).toFixed(1)}× faster</b>`)+`<br><span>${WHY[st.task]}</span>`;
>  document.getElementById('lanes').innerHTML=[['B','B-rep kernel on CPU',M.B,M.TB],['F','Field on GPU',M.F,M.TF]].map(([k,n,S,T])=>`<div class="lane"><div class="lh"><b>${n}</b><span>${fmt(T)}</span></div><div class="track" id="tr${k}">${S.map(s=>`<div class="bar" data-t="${s.t}" style="left:${s.t/mx*100}%;width:${Math.max(s.d/mx*100,0.4)}%;background:${COL[s.c]}"></div>`).join('')}<div class="ph"  …
>  cancelAnimationFrame(raf);t0=performance.now();raf=requestAnimationFrame(frame);}
> document.querySelectorAll('#task button').forEach(b=>b.addEventListener('click',()=>{document.querySelectorAll('#task button').forEach(x=>x.classList.remove('on'));b.classList.add('on');st.task=b.dataset.v;run();}));
> document.getElementById('n').addEventListener('input',e=>{st.n=+e.target.value;run();});
> document.getElementById('run').addEventListener('click',run);
> run();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips: with [[interactivesw06-cpu-gpu-fields.html]], [[interactivesw07-brep-pipeline.html]], [[interactivesw09-gpu-generations.html]], [[interactivesw10-two-chip-race.html]]
<!-- context:end -->

## Connections
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `references` [EXTRACTED]
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - `references` [EXTRACTED]
- [[Four jobs raced, B-rep kernel on CPU against field on GPU build the part, edit every hole, measure 1M scan points, redraw one frame]] - `references` [EXTRACTED]
- [[In a field a Boolean is one more max() and an edit changes one number; there is no topology to rebuild]] - `references` [EXTRACTED]
- [[Part two CPU versus GPU (w06 to w10)]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[imgbrep-vs-field.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages