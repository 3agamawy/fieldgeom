---
source_file: "docs/interactives/w09-gpu-generations.html"
type: "concept"
community: "Explainer Pages"
location: "L40"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Five devices compared: i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]] · [docs/interactives/w09-gpu-generations.html:40-64](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w09-gpu-generations.html:40)

```html
const D=[
 {id:'cpu',n:'i7-8700K',s:'CPU baseline (2017)',f32:0.82,f64:0.41,eff:0.5,pcie:0,launch:2,bw:41,disp:true},
 {id:'1080',n:'GTX 1080',s:'2016 · CUDA',f32:8.9,f64:0.28,eff:0.4,pcie:12,launch:10,bw:320,disp:true},
 {id:'9070',n:'RX 9070 XT',s:'2025 · HIP, not CUDA',f32:48.7,f64:1.52,eff:0.4,pcie:50,launch:8,bw:640,disp:true},
 {id:'5090',n:'RTX 5090',s:'2025 · CUDA',f32:104.8,f64:1.64,eff:0.4,pcie:50,launch:5,bw:1792,disp:true},
 {id:'h200',n:'H200 SXM',s:'2024 · data centre',f32:67,f64:34,eff:0.4,pcie:50,launch:5,bw:4800,disp:false}];
const st={job:'frame',prec:32,cert:1,faces:0.5};
const facesN=()=>Math.max(2,Math.round(Math.pow(10,st.faces*Math.log10(5000))));
const fmt=us=>us<1000?(us<10?us.toFixed(1):Math.round(us))+' µs':us<1e6?(us/1000).toFixed(us<1e4?2:1)+' ms':(us/1e6).toFixed(2)+' s';
function job(){const F=facesN(),fl=30*(1+4*Math.log2(F))*(st.cert?2:1),b=st.prec/8;
 if(st.job==='frame')return {evals:2.07e6*40,fl,inB:0,outB:2.07e6*4,stay:true,label:'frame'};
 if(st.job==='insp')return {evals:1e6,fl,inB:1e6*3*b,outB:1e6*b*(st.cert?2:1),stay:false,label:'1M points'};
 return {evals:16.8e6,fl:fl*3,inB:0,outB:0,stay:true,label:'bricks'};}
function time(d){const j=job(),peak=(st.prec===32?d.f32:d.f64)*1e12*d.eff;const comp=j.evals*j.fl/peak*1e6;
 let ov=d.launch;if(d.pcie){let bytes=j.inB+j.outB;if(j.stay&&st.job==='frame'&&d.disp)bytes=0;ov+=bytes/(d.pcie*1e9)*1e6+(bytes?0:0);}
 return {comp,ov,tot:comp+ov};}
const LO=1,HI=1e7,lx=v=>Math.max(0,Math.min(1,(Math.log10(v)-Math.log10(LO))/(Math.log10(HI)-Math.log10(LO))));
function draw(){document.getElementById('fv').textContent=facesN().toLocaleString();
 const T=D.map(d=>({d,...time(d)})),base=T[1].tot,cpu=T[0].tot;
 document.getElementById('rows').innerHTML=T.map((t,i)=>{const wTot=lx(t.tot),wOv=lx(t.ov),
  sp=i===0?'baseline':i===1?`${(cpu/t.tot).toFixed(1)}× CPU`:`${(base/t.tot).toFixed(1)}× 1080`;
  const fps=st.job==='frame'?` · ${Math.round(1e6/t.tot).toLocaleString()} fps`:'';
  return `<div class="r"><div class="nm">${t.d.n}<span>${t.d.s}</span></div><div class="trk" data-i="${i}">
  <div class="seg2" style="left:0;width:calc(${wOv*100}% - 1px);background:#B4B2A9;border-radius:4px 0 0 4px"></div>
  <div class="seg2" style="left:${wOv*100}%;width:${Math.max(wTot-wOv,0.004)*100}%;background:#1D9E75;border-radius:0 4px 4px 0"></div>
```
<!-- context:end -->

## Connections
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - `conceptually_related_to` [INFERRED]
- [[GPU figures from AMD (RX 9070 XT), TechPowerUp (RTX 5090) and the NVIDIA H200 datasheet; all illustrative until step 4 measures them]] - `references` [EXTRACTED]
- [[Race any two of five chips on the same field, with precision, resolution and face count]] - `references` [INFERRED]
- [[interactivesw09-gpu-generations.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages