---
source_file: "docs/interactives/w10-two-chip-race.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w10-two-chip-race.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w10-two-chip-race.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w10-two-chip-race.html) · 105 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (105 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Two-chip race</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> .row{display:flex;flex-wrap:wrap;gap:16px;padding:.5rem 0}
> .pane{flex:1 1 300px;border:0.5px solid var(--border);border-radius:12px;padding:12px;min-width:0}
> .pane select{font:inherit;font-size:16px;font-weight:500;color:var(--text-primary);background:transparent;border:0.5px solid var(--border-strong);border-radius:var(--radius);padding:3px 6px;margin-bottom:4px;max-width:100%}
> .pane select option{color:#1f1e1d}
> .sub{font-size:13px;color:var(--text-secondary);margin:0 0 8px;min-height:38px}
> .chip{width:100%;height:44px;display:block;margin-bottom:8px}
> .img{width:100%;aspect-ratio:8/5;display:block;image-rendering:pixelated;border-radius:6px;background:var(--surface-0)}
> .t{font-size:13px;color:var(--text-secondary);margin-top:8px;line-height:1.6;min-height:62px}
> .t b{font-weight:500;color:var(--text-primary)}
> .ctl{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:13px;color:var(--text-secondary);margin:8px 0}
> .seg button{font:inherit;font-size:13px;padding:4px 10px;border:0.5px solid var(--border-strong);background:transparent;color:var(--text-secondary);cursor:pointer;margin:0}
> .seg button:first-child{border-radius:var(--radius) 0 0 var(--radius)}
> .seg button:last-child{border-radius:0 var(--radius) var(--radius) 0}
> .seg button+button{border-left:none}
> .seg button.on{background:var(--bg-accent);color:var(--text-accent)}
> #run{font:inherit;font-size:13px;padding:5px 14px;border-radius:var(--radius);border:0.5px solid var(--border-strong);background:transparent;color:var(--text-primary);cursor:pointer}
> #verdict{font-size:14px;color:var(--text-primary);margin:6px 0}
> </style>
> <h2 class="sr-only">Interactive race rendering the same distance field on two chosen chips among an i7-8700K CPU, GTX 1080, RX 9070 XT, RTX 5090 and H200, with precision, resolution and face-count controls.</h2>
> <div class="ctl"><span style="min-width:110px">Precision</span><span class="seg" id="prec"><button data-v="32" class="on">float32</button><button data-v="64">float64</button></span></div>
> <div class="ctl"><span style="min-width:110px">Points (pixels)</span><span class="seg" id="res"><button data-v="0">24×15</button><button data-v="1">96×60</button><button data-v="2" class="on">192×120</button></span></div>
> <div class="ctl"><span style="min-width:110px">Faces in the part</span><input type="range" id="faces" min="0" max="1" step="0.01" value="0.5" style="flex:1"><span id="fv" style="min-width:48px"></span></div>
> <div class="ctl"><span style="min-width:110px">Show</span><span class="seg" id="view"><button data-v="img" class="on">result</button><button data-v="heat">cost per point</button></span><button id="run">Run again</button></div>
> <div id="verdict"></div>
> <div class="row">
> <div class="pane"><select id="selA"></select><p class="sub" id="subA"></p><canvas class="chip" id="chipA"></canvas><canvas class="img" id="imgA"></canvas><div class="t" id="tA"></div></div>
> <div class="pane"><select id="selB"></select><p class="sub" id="subB"></p><canvas class="chip" id="chipB"></canvas><canvas class="img" id="imgB"></canvas><div class="t" id="tB"></div></div>
> </div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary)">
> <span><span style="display:inline-block;width:12px;height:12px;background:#EF9F27;vertical-align:middle;border-radius:2px"></span> being computed now</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#5DCAA5;vertical-align:middle;border-radius:2px"></span> done</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#D85A30;vertical-align:middle;border-radius:2px"></span> cost view: more ray steps</span>
> <span>Modelled from peak specs, not measured. Animation is slowed down to the same scale for both.</span>
> </div>
> <script>
> const dark=(document.documentElement.dataset.mode||(matchMedia('(prefers-color-scheme: dark)').matches?'dark':'light'))==='dark';
> const DEV={
>  cpu:{n:'CPU, i7-8700K',cpu:1,cores:6,w:{32:8,64:4},32:0.82e12,64:0.41e12,note:'2017 desktop CPU'},
>  g1080:{n:'GPU, GTX 1080',lanes:2560,32:8.9e12,64:0.28e12,launch:10e-6,pcie:12e9,note:'2016 · the machine in the brief'},
>  g9070:{n:'GPU, RX 9070 XT',lanes:4096,32:48.7e12,64:1.52e12,launch:8e-6,pcie:50e9,note:'2025 · stand-in for the unreleased 9080 · HIP, not CUDA'},
>  g5090:{n:'GPU, RTX 5090',lanes:21760,32:104.8e12,64:1.64e12,launch:5e-6,pcie:50e9,note:'2025 · CUDA'},
>  h200:{n:'GPU, H200 SXM',lanes:16896,32:67e12,64:34e12,launch:5e-6,pcie:50e9,note:'2024 data centre · no display out'}};
> const RES=[[24,15],[96,60],[192,120]];
> const st={prec:32,res:2,faces:0.5,view:'img',A:'g1080',B:'g5090'};
> const cache={};
> function sdBox(x,y,z){const qx=Math.abs(x)-1.6,qy=Math.abs(y)-.25,qz=Math.abs(z)-1;return Math.hypot(Math.max(qx,0),Math.max(qy,0),Math.max(qz,0))+Math.min(Math.max(qx,qy,qz),0);}
> function f(x,y,z){return Math.max(sdBox(x,y,z),.45-Math.hypot(x-.4,z));}
> function render(W,H){if(cache[W])return cache[W];const yaw=.65,pi=.55,cp=Math.cos(pi);const ro=[5.4*cp*Math.sin(yaw),5.4*Math.sin(pi),5.4*cp*Math.cos(yaw)];
>  const n=v=>{const l=Math.hypot(...v);return v.map(a=>a/l);},cr=(a,c)=>[a[1]*c[2]-a[2]*c[1],a[2]*c[0]-a[0]*c[2],a[0]*c[1]-a[1]*c[0]];
>  const fw=n(ro.map(a=>-a)),r=n(cr(fw,[0,1,0])),u=cr(r,fw),L=n([.5,.9,.4]);const steps=new Uint16Array(W*H),shade=new Float32Array(W*H);
>  for(let j=0;j<H;j++)for(let i=0;i<W;i++){const ux=(i+.5-W/2)/H*1.25,uy=(H/2-j-.5)/H*1.25;const rd=n([0,1,2].map(k=>fw[k]*1.9+ux*r[k]+uy*u[k]));
>   let t=0,s=0,hit=false;for(;s<90;s++){const p=[ro[0]+rd[0]*t,ro[1]+rd[1]*t,ro[2]+rd[2]*t];const d=f(...p);if(d<.001*t){hit=true;break;}t+=d;if(t>12)break;}
>   const k=j*W+i;steps[k]=s+1;
>   if(hit){const p=[ro[0]+rd[0]*t,ro[1]+rd[1]*t,ro[2]+rd[2]*t],e=1e-3;const g=n([f(p[0]+e,p[1],p[2])-f(p[0]-e,p[1],p[2]),f(p[0],p[1]+e,p[2])-f(p[0],p[1]-e,p[2]),f(p[0],p[1],p[2]+e)-f(p[0],p[1],p[2]-e)]);shade[k]=.5+.5*Math.max(0,g[0]*L[0]+g[1]*L[1]+g[2]*L[2]);}else shade[k]=-1;}
>  let mx=0;steps.forEach(v=>{if(v>mx)mx=v;});return cache[W]={W,H,steps,shade,mx};}
> const facesN=()=>Math.round(Math.pow(10,st.faces*Math.log10(5000)))||1;
> const flop=()=>30*(1+4*Math.log2(Math.max(2,facesN())));
> function sched(d,R){const {W,H,steps}=R,N=W*H,fl=flop(),P=st.prec;const X={start:new Float64Array(N),end:new Float64Array(N),groups:[]};
>  if(d.cpu){const w=d.w[P],lane=d[P]/(d.cores*w),free=new Array(d.cores).fill(2e-6);
>   for(let j=0;j<H;j++)for(let i=0;i<W;i+=w){let m=0;const idx=[];for(let k=i;k<Math.min(i+w,W);k++){idx.push(j*W+k);m=Math.max(m,steps[j*W+k]);}
>    let c=0;for(let q=1;q<free.length;q++)if(free[q]<free[c])c=q;const t0=free[c],t1=t0+m*fl/lane;free[c]=t1;idx.forEach(k=>{X.start[k]=t0;X.end[k]=t1;});X.groups.push({c,t0,t1});}
>   X.T=Math.max(...free);X.slots=d.cores;return X;}
>  const slots=d.lanes/32,lane=d[P]/d.lanes,ovh=d.launch+(N*16)/d.pcie;const free=new Array(slots).fill(ovh);let used=0,paid=0;
>  for(let tj=0;tj<H;tj+=4)for(let ti=0;ti<W;ti+=8){let m=0;const idx=[];for(let j=tj;j<Math.min(tj+4,H);j++)for(let i=ti;i<Math.min(ti+8,W);i++){idx.push(j*W+i);m=Math.max(m,steps[j*W+i]);used+=steps[j*W+i];}
>   paid+=m*32;let s=0;for(let q=1;q<slots;q++)if(free[q]<free[s])s=q;const t0=free[s],t1=t0+m*fl/lane;free[s]=t1;idx.forEach(k=>{X.start[k]=t0;X.end[k]=t1;});X.groups.push({c:s,t0,t1});}
>  X.T=Math.max(...free);X.ovh=ovh;X.eff=used/paid;X.slots=slots;X.tiles=X.groups.length;return X;}
> const fmt=s=>s<1e-3?(s*1e6).toFixed(s<1e-5?1:0)+' µs':(s*1e3).toFixed(s<1e-2?2:1)+' ms';
> let R,SA,SB,t0=0,dur=5000,raf=0;
> function colDone(k){if(st.view==='heat'){const a=R.steps[k]/R.mx;return [Math.round(250-30*a),Math.round(199-130*a),Math.round(117-70*a)];}
>  const s=R.shade[k];if(s<0)return dark?[44,44,42]:[241,239,232];return dark?[Math.round(30+60*s),Math.round(110+90*s),Math.round(85+75*s)]:[Math.round(60+100*s),Math.round(140+80*s),Math.round(115+80*s)];}
> function drawImg(cv,X,now){const {W,H}=R;if(cv.width!==W){cv.width=W;cv.height=H;}const ctx=cv.getContext('2d');const id=ctx.createImageData(W,H),p=id.data;const pend=dark?[60,60,58]:[211,209,199];
>  for(let k=0;k<W*H;k++){let c;if(now>=X.end[k])c=colDone(k);else if(now>=X.start[k])c=[239,159,39];else c=pend;p[k*4]=c[0];p[k*4+1]=c[1];p[k*4+2]=c[2];p[k*4+3]=255;}ctx.putImageData(id,0,0);}
> function drawChip(cv,X,now,d){const dpr=window.devicePixelRatio||1,Wc=cv.clientWidth,Hc=cv.clientHeight;if(cv.width!==Math.round(Wc*dpr)){cv.width=Math.round(Wc*dpr);cv.height=Math.round(Hc*dpr);}
>  const ctx=cv.getContext('2d');ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,Wc,Hc);const n=X.slots,busy=new Uint8Array(n);X.groups.forEach(g=>{if(now>=g.t0&&now<g.t1)busy[g.c]=1;});
>  let cols,rows,gap;if(d.cpu){cols=n;rows=1;gap=6;}else{cols=Math.ceil(Math.sqrt(n*Wc/Hc));rows=Math.ceil(n/cols);gap=n>200?1:2;}
>  const bw=(Wc-gap*(cols-1))/cols,bh=(Hc-gap*(rows-1))/rows;
>  for(let q=0;q<n;q++){const x=(q%cols)*(bw+gap),y=Math.floor(q/cols)*(bh+gap);ctx.fillStyle=busy[q]?'#EF9F27':(dark?'#444441':'#D3D1C7');ctx.fillRect(x,y,bw,bh);
>   if(d.cpu){const L=d.w[st.prec];ctx.fillStyle=busy[q]?'#854F0B':(dark?'#5F5E5A':'#B4B2A9');for(let l=0;l<L;l++)ctx.fillRect(x+4+l*((bw-8)/L),y+bh-8,(bw-8)/L-2,4);}}}
> function txt(id,X,d,now){const done=now>=X.T;let s=`<b>${done?'Done in '+fmt(X.T):(!d.cpu&&now<X.ovh?'Launching and copying… ':'Working… ')+fmt(now)}</b><br>`;
>  if(d.cpu)s+=`6 cores each take ${d.w[st.prec]} neighbouring points at a time. Few workers, each fast and flexible.`;
>  else{s+=`Launch and copy ${fmt(X.ovh)}. ${X.tiles} warps of work for ${X.slots} warp slots${X.tiles<X.slots?`: ${Math.round((1-X.tiles/X.slots)*100)}% of the chip sits idle`:''}. ${Math.round(X.eff*100)}% of lane work is useful.`;}
>  document.getElementById(id).innerHTML=s;}
> function frame(ts){const now=Math.min(1,(ts-t0)/dur)*Math.max(SA.T,SB.T);const dA=DEV[st.A],dB=DEV[st.B];
>  drawImg(document.getElementById('imgA'),SA,now);drawImg(document.getElementById('imgB'),SB,now);
>  drawChip(document.getElementById('chipA'),SA,now,dA);drawChip(document.getElementById('chipB'),SB,now,dB);
>  txt('tA',SA,dA,now);txt('tB',SB,dB,now);if(ts-t0<dur)raf=requestAnimationFrame(frame);}
> function sub(d){const P=st.prec,pk=(d[P]/1e12).toFixed(2);if(d.cpu)return `6 cores × ${d.w[P]} SIMD lanes · ${pk} TFLOPS peak in float${P} · ${d.note}`;
>  const r=Math.round(d[32]/d[64]);return `${d.lanes.toLocaleString()} lanes = ${d.lanes/32} warps × 32 · ${pk} TFLOPS peak in float${P}${P==64?` (1:${r<3?2:r} rate)`:''} · ${d.note}`;}
> function run(){R=render(...RES[st.res]);const dA=DEV[st.A],dB=DEV[st.B];SA=sched(dA,R);SB=sched(dB,R);
>  document.getElementById('fv').textContent=facesN().toLocaleString();
>  document.getElementById('subA').textContent=sub(dA);document.getElementById('subB').textContent=sub(dB);
>  const r=SA.T/SB.T,nm=d=>d.n.split(', ')[1];
>  document.getElementById('verdict').innerHTML=(r>=1?`${nm(dB)} is <b style="font-weight:500">${r.toFixed(r<10?1:0)}× faster</b> than ${nm(dA)}`:`${nm(dA)} is <b style="font-weight:500">${(1/r).toFixed(1/r<10?1:0)}× faster</b> than ${nm(dB)}`)+` on ${(R.W*R.H).toLocaleString()} points, ${facesN().toLocaleString()} faces, float${st.prec}.`;
>  cancelAnimationFrame(raf);t0=performance.now();raf=requestAnimationFrame(frame);}
> ['A','B'].forEach(k=>{const s=document.getElementById('sel'+k);s.innerHTML=Object.entries(DEV).map(([id,d])=>`<option value="${id}" ${st[k]===id?'selected':''}>${d.n}</option>`).join('');s.addEventListener('change',()=>{st[k]=s.value;run();});});
> function seg(id,key,num){document.querySelectorAll('#'+id+' button').forEach(b=>b.addEventListener('click',()=>{document.querySelectorAll('#'+id+' button').forEach(x=>x.classList.remove('on'));b.classList.add('on');st[key]=num?+b.dataset.v:b.dataset.v;if(key==='view'){cancelAnimationFrame(raf);frame(t0+dur);}else run();}));}
> seg('prec','prec',true);seg('res','res',true);seg('view','view',false);
> document.getElementById('faces').addEventListener('input',e=>{st.faces=+e.target.value;run();});
> document.getElementById('run').addEventListener('click',run);
> run();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips: with [[interactivesw06-cpu-gpu-fields.html]], [[interactivesw07-brep-pipeline.html]], [[interactivesw08-brep-vs-field.html]], [[interactivesw09-gpu-generations.html]]
<!-- context:end -->

## Connections
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Part two CPU versus GPU (w06 to w10)]] - `references` [EXTRACTED]
- [[Race any two of five chips on the same field, with precision, resolution and face count]] - `references` [EXTRACTED]
- [[Too little work leaves most warp slots of a big chip idle]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[imgtwo-chip-race.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages