---
source_file: "docs/interactives/w09-gpu-generations.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w09-gpu-generations.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w09-gpu-generations.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w09-gpu-generations.html) · 83 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (83 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>GPU generations</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> .ctl{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:13px;color:var(--text-secondary);margin:8px 0}
> .ctl input[type=range]{flex:1}
> .seg button{font:inherit;font-size:13px;padding:4px 10px;border:0.5px solid var(--border-strong);background:transparent;color:var(--text-secondary);cursor:pointer;margin:0}
> .seg button:first-child{border-radius:var(--radius) 0 0 var(--radius)}
> .seg button:last-child{border-radius:0 var(--radius) var(--radius) 0}
> .seg button+button{border-left:none}
> .seg button.on{background:var(--bg-accent);color:var(--text-accent)}
> #chart{position:relative;margin-top:14px}
> .r{display:grid;grid-template-columns:150px 1fr;gap:10px;align-items:center;margin:0 0 10px}
> .nm{font-size:13px;color:var(--text-primary);line-height:1.3}
> .nm span{display:block;font-size:12px;color:var(--text-muted)}
> .trk{position:relative;height:26px}
> .seg2{position:absolute;top:3px;height:20px}
> .val{position:absolute;top:4px;font-size:12px;color:var(--text-secondary);white-space:nowrap}
> .val b{font-weight:500;color:var(--text-primary)}
> .axis{display:grid;grid-template-columns:150px 1fr;gap:10px}
> .ax{position:relative;height:18px;border-top:0.5px solid var(--border)}
> .tk{position:absolute;top:3px;font-size:11px;color:var(--text-muted);transform:translateX(-50%)}
> #tip{position:absolute;pointer-events:none;background:var(--surface-2);border:0.5px solid var(--border-strong);border-radius:8px;padding:8px 10px;font-size:12px;color:var(--text-secondary);line-height:1.6;display:none;z-index:2;max-width:260px}
> #tip b{font-weight:500;color:var(--text-primary)}
> #note{font-size:13px;color:var(--text-secondary);line-height:1.6;margin-top:6px}
> #note b{font-weight:500;color:var(--text-primary)}
> </style>
> <h2 class="sr-only">Modelled time for fieldgeom field jobs on an i7-8700K CPU, GTX 1080, RX 9070 XT, RTX 5090 and H200, by job, precision, face count and certified bounds, on a log time scale split into compute and launch-plus-copy overhead.</h2>
> <div class="ctl"><span style="min-width:110px">Job</span><span class="seg" id="job"><button data-v="frame" class="on">Render 1080p frame</button><button data-v="insp">Inspect 1M points</button><button data-v="brick">Build 256³ brick cache</button></span></div>
> <div class="ctl"><span style="min-width:110px">Precision</span><span class="seg" id="prec"><button data-v="32" class="on">float32</button><button data-v="64">float64</button></span>
> <span style="margin-left:12px">Certified bounds</span><span class="seg" id="cert"><button data-v="0">off</button><button data-v="1" class="on">on</button></span></div>
> <div class="ctl"><span style="min-width:110px">Faces in the part</span><input type="range" id="faces" min="0" max="1" step="0.01" value="0.5"><span id="fv" style="min-width:48px"></span></div>
> <div id="chart"><div id="rows"></div><div class="axis"><div></div><div class="ax" id="ax"></div></div><div id="tip"></div></div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:4px">
> <span><span style="display:inline-block;width:12px;height:12px;background:#1D9E75;vertical-align:middle;border-radius:2px"></span> compute</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#B4B2A9;vertical-align:middle;border-radius:2px"></span> launch + copy over PCIe</span>
> <span>Log time scale. Modelled from peak specs at 40% GPU / 50% CPU efficiency, not measured. Hover a bar for details.</span>
> </div>
> <div id="note"></div>
> <script>
> const D=[
>  {id:'cpu',n:'i7-8700K',s:'CPU baseline (2017)',f32:0.82,f64:0.41,eff:0.5,pcie:0,launch:2,bw:41,disp:true},
>  {id:'1080',n:'GTX 1080',s:'2016 · CUDA',f32:8.9,f64:0.28,eff:0.4,pcie:12,launch:10,bw:320,disp:true},
>  {id:'9070',n:'RX 9070 XT',s:'2025 · HIP, not CUDA',f32:48.7,f64:1.52,eff:0.4,pcie:50,launch:8,bw:640,disp:true},
>  {id:'5090',n:'RTX 5090',s:'2025 · CUDA',f32:104.8,f64:1.64,eff:0.4,pcie:50,launch:5,bw:1792,disp:true},
>  {id:'h200',n:'H200 SXM',s:'2024 · data centre',f32:67,f64:34,eff:0.4,pcie:50,launch:5,bw:4800,disp:false}];
> const st={job:'frame',prec:32,cert:1,faces:0.5};
> const facesN=()=>Math.max(2,Math.round(Math.pow(10,st.faces*Math.log10(5000))));
> const fmt=us=>us<1000?(us<10?us.toFixed(1):Math.round(us))+' µs':us<1e6?(us/1000).toFixed(us<1e4?2:1)+' ms':(us/1e6).toFixed(2)+' s';
> function job(){const F=facesN(),fl=30*(1+4*Math.log2(F))*(st.cert?2:1),b=st.prec/8;
>  if(st.job==='frame')return {evals:2.07e6*40,fl,inB:0,outB:2.07e6*4,stay:true,label:'frame'};
>  if(st.job==='insp')return {evals:1e6,fl,inB:1e6*3*b,outB:1e6*b*(st.cert?2:1),stay:false,label:'1M points'};
>  return {evals:16.8e6,fl:fl*3,inB:0,outB:0,stay:true,label:'bricks'};}
> function time(d){const j=job(),peak=(st.prec===32?d.f32:d.f64)*1e12*d.eff;const comp=j.evals*j.fl/peak*1e6;
>  let ov=d.launch;if(d.pcie){let bytes=j.inB+j.outB;if(j.stay&&st.job==='frame'&&d.disp)bytes=0;ov+=bytes/(d.pcie*1e9)*1e6+(bytes?0:0);}
>  return {comp,ov,tot:comp+ov};}
> const LO=1,HI=1e7,lx=v=>Math.max(0,Math.min(1,(Math.log10(v)-Math.log10(LO))/(Math.log10(HI)-Math.log10(LO))));
> function draw(){document.getElementById('fv').textContent=facesN().toLocaleString();
>  const T=D.map(d=>({d,...time(d)})),base=T[1].tot,cpu=T[0].tot;
>  document.getElementById('rows').innerHTML=T.map((t,i)=>{const wTot=lx(t.tot),wOv=lx(t.ov),
>   sp=i===0?'baseline':i===1?`${(cpu/t.tot).toFixed(1)}× CPU`:`${(base/t.tot).toFixed(1)}× 1080`;
>   const fps=st.job==='frame'?` · ${Math.round(1e6/t.tot).toLocaleString()} fps`:'';
>   return `<div class="r"><div class="nm">${t.d.n}<span>${t.d.s}</span></div><div class="trk" data-i="${i}">
>   <div class="seg2" style="left:0;width:calc(${wOv*100}% - 1px);background:#B4B2A9;border-radius:4px 0 0 4px"></div>
>   <div class="seg2" style="left:${wOv*100}%;width:${Math.max(wTot-wOv,0.004)*100}%;background:#1D9E75;border-radius:0 4px 4px 0"></div>
>   <div class="val" style="left:calc(${wTot*100}% + 6px)"><b>${fmt(t.tot)}</b> · ${sp}${fps}</div></div></div>`;}).join('');
>  const ax=document.getElementById('ax');ax.innerHTML='';document.querySelectorAll('.grid').forEach(g=>g.remove());
>  [10,100,1e3,1e4,1e5,1e6].forEach(v=>{const p=lx(v)*100;ax.innerHTML+=`<span class="tk" style="left:${p}%">${fmt(v)}</span>`;});
>  document.querySelectorAll('.trk').forEach(el=>{const i=+el.dataset.i,t=T[i];
>   el.onmousemove=e=>{const tip=document.getElementById('tip'),c=document.getElementById('chart').getBoundingClientRect();
>    tip.style.display='block';tip.style.left=Math.min(e.clientX-c.left+12,c.width-270)+'px';tip.style.top=(e.clientY-c.top+12)+'px';
>    tip.innerHTML=`<b>${t.d.n}</b><br>Compute ${fmt(t.comp)} · launch + copy ${fmt(t.ov)}<br>Peak float32 ${t.d.f32} TF · float64 ${t.d.f64} TF (${t.d.f32/t.d.f64<3?'1:2':'1:'+Math.round(t.d.f32/t.d.f64)})<br>Memory ${t.d.bw>=1000?(t.d.bw/1000).toFixed(1)+' TB/s':t.d.bw+' GB/s'}${t.d.pcie?' · PCIe '+t.d.pcie+' GB/s':''}${!t.d.disp?'<br>No display output: frames copy back to host':''}`;};
>   el.onmouseleave=()=>{document.getElementById('tip').style.display='none';};});
>  let n;const f=T.find(x=>x.d.id==='5090'),h=T.find(x=>x.d.id==='h200');
>  if(st.prec===32)n=`<b>float32:</b> the RTX 5090 leads at ${(base/f.tot).toFixed(0)}× the 1080. The H200 has less float32 than a 5090; its price buys float64, memory and capacity.`;
>  else n=`<b>float64:</b> consumer cards run float64 at 1/32 to 1/64 speed, so the 5090 is only ${(base/f.tot).toFixed(0)}× the 1080. The H200 runs float64 at half its float32 rate: ${(f.tot/h.tot).toFixed(0)}× faster than a 5090 here. That's the card that could run fieldgeom's float64 reference directly.`;
>  if(st.job==='insp')n+=` For 1M points, copying over PCIe is a large share of GPU time: keeping data on the GPU matters as much as the chip.`;
>  document.getElementById('note').innerHTML=n;}
> function seg(id,key,num){document.querySelectorAll('#'+id+' button').forEach(b=>b.addEventListener('click',()=>{document.querySelectorAll('#'+id+' button').forEach(x=>x.classList.remove('on'));b.classList.add('on');st[key]=num?+b.dataset.v:b.dataset.v;draw();}));}
> seg('job','job',false);seg('prec','prec',true);seg('cert','cert',true);
> document.getElementById('faces').addEventListener('input',e=>{st.faces=+e.target.value;draw();});
> draw();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips: with [[interactivesw06-cpu-gpu-fields.html]], [[interactivesw07-brep-pipeline.html]], [[interactivesw08-brep-vs-field.html]], [[interactivesw10-two-chip-race.html]]
<!-- context:end -->

## Connections
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - `references` [EXTRACTED]
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Five devices compared i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency]] - `references` [EXTRACTED]
- [[For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip]] - `references` [EXTRACTED]
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - `references` [EXTRACTED]
- [[Part two CPU versus GPU (w06 to w10)]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages