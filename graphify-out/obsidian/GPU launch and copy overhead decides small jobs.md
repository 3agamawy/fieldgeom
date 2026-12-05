---
source_file: "docs/interactives/w06-cpu-gpu-fields.html"
type: "concept"
community: "Explainer Pages"
location: "L63"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# GPU launch and copy overhead decides small jobs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]] · [docs/interactives/w06-cpu-gpu-fields.html:63-87](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w06-cpu-gpu-fields.html:63)

```html
 const ovh=10e-6+(N*16)/12e9;const gfree=new Array(slots).fill(ovh);let used=0,paid=0;
 for(let tj=0;tj<H;tj+=4)for(let ti=0;ti<W;ti+=8){let m=0;const idx=[];for(let j=tj;j<Math.min(tj+4,H);j++)for(let i=ti;i<Math.min(ti+8,W);i++){idx.push(j*W+i);m=Math.max(m,steps[j*W+i]);used+=steps[j*W+i];}
  paid+=m*32;let s=0;for(let q=1;q<slots;q++)if(gfree[q]<gfree[s])s=q;const t0=gfree[s],t1=t0+m*fl/laneG;gfree[s]=t1;idx.forEach(k=>{G.start[k]=t0;G.end[k]=t1;});G.groups.push({c:s,t0,t1});}
 G.T=Math.max(...gfree);G.ovh=ovh;G.eff=used/paid;C.evals=cpuWork;return {C,G};}
const fmt=s=>s<1e-3?(s*1e6).toFixed(s<1e-5?1:0)+' µs':(s*1e3).toFixed(s<1e-2?2:1)+' ms';
let R,S,t0=0,dur=5000,raf=0;
function colDone(k,steps){if(st.view==='heat'){const a=steps[k]/R.mx;return [Math.round(250-30*a),Math.round(199-130*a),Math.round(117-70*a)];}
 const s=R.shade[k];if(s<0)return dark?[44,44,42]:[241,239,232];return dark?[Math.round(30+60*s),Math.round(110+90*s),Math.round(85+75*s)]:[Math.round(60+100*s),Math.round(140+80*s),Math.round(115+80*s)];}
function drawImg(cv,X,now){const {W,H,steps}=R;if(cv.width!==W){cv.width=W;cv.height=H;}const ctx=cv.getContext('2d');const id=ctx.createImageData(W,H),p=id.data;const pend=dark?[60,60,58]:[211,209,199];
 for(let k=0;k<W*H;k++){let c;if(now>=X.end[k])c=colDone(k,steps);else if(now>=X.start[k])c=[239,159,39];else c=pend;p[k*4]=c[0];p[k*4+1]=c[1];p[k*4+2]=c[2];p[k*4+3]=255;}ctx.putImageData(id,0,0);}
function drawChip(cv,X,now,n,cols,lanes){const dpr=window.devicePixelRatio||1,Wc=cv.clientWidth,Hc=cv.clientHeight;if(cv.width!==Math.round(Wc*dpr)){cv.width=Math.round(Wc*dpr);cv.height=Math.round(Hc*dpr);}
 const ctx=cv.getContext('2d');ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,Wc,Hc);const busy=new Uint8Array(n);X.groups.forEach(g=>{if(now>=g.t0&&now<g.t1)busy[g.c]=1;});
 const rows=Math.ceil(n/cols),gap=n>20?2:6,bw=(Wc-gap*(cols-1))/cols,bh=(Hc-gap*(rows-1))/rows;
 for(let q=0;q<n;q++){const x=(q%cols)*(bw+gap),y=Math.floor(q/cols)*(bh+gap);ctx.fillStyle=busy[q]?'#EF9F27':(dark?'#444441':'#D3D1C7');ctx.fillRect(x,y,bw,bh);
  if(lanes&&bw>30){ctx.fillStyle=busy[q]?'#854F0B':(dark?'#5F5E5A':'#B4B2A9');for(let l=0;l<lanes;l++)ctx.fillRect(x+4+l*((bw-8)/lanes),y+bh-8,(bw-8)/lanes-2,4);}}}
function frame(ts){const now=Math.min(1,(ts-t0)/dur)*Math.max(S.C.T,S.G.T);
 drawImg(document.getElementById('ci'),S.C,now);drawImg(document.getElementById('gi'),S.G,now);
 drawChip(document.getElementById('cc'),S.C,now,6,6,SPEC.cpu.w[st.prec]);drawChip(document.getElementById('gc'),S.G,now,80,20,0);
 const cd=now>=S.C.T,gd=now>=S.G.T,gl=now<S.G.ovh;
 document.getElementById('ct').innerHTML=`<b>${cd?'Done in '+fmt(S.C.T):'Working… '+fmt(now)}</b><br>6 cores each take ${SPEC.cpu.w[st.prec]} neighbouring points at a time. Few workers, each fast and flexible.`;
 document.getElementById('gt').innerHTML=`<b>${gd?'Done in '+fmt(S.G.T):gl?'Launching and copying… '+fmt(now):'Working… '+fmt(now)}</b><br>Launch and copy overhead ${fmt(S.G.ovh)}. Warps of 32 points move in lockstep: ${Math.round(S.G.eff*100)}% of lane work is useful, the rest is waiting for the slowest ray in the warp.`;
 if(ts-t0<dur)raf=requestAnimationFrame(frame);}
function run(){R=render(...RES[st.res]);S=schedule(R);
 document.getElementById('fv').textContent=facesN().toLocaleString();
 document.getElementById('csub').textContent=`6 cores × ${SPEC.cpu.w[st.prec]} SIMD lanes · ${(SPEC.cpu[st.prec]/1e12).toFixed(2)} TFLOPS peak in float${st.prec}`;
```
<!-- context:end -->

## Connections
- [[For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip]] - `semantically_similar_to` [INFERRED]
- [[Too little work leaves most warp slots of a big chip idle]] - `conceptually_related_to` [INFERRED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Explainer_Pages