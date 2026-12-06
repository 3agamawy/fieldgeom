---
source_file: "docs/interactives/w06-cpu-gpu-fields.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w06-cpu-gpu-fields.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w06-cpu-gpu-fields.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w06-cpu-gpu-fields.html) · 97 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (97 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>CPU vs GPU on fields</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> .row{display:flex;flex-wrap:wrap;gap:16px;padding:.5rem 0}
> .pane{flex:1 1 300px;border:0.5px solid var(--border);border-radius:12px;padding:12px;min-width:0}
> .pane h3{margin:0 0 2px;font-size:16px}
> .sub{font-size:13px;color:var(--text-secondary);margin:0 0 8px}
> .chip{width:100%;height:44px;display:block;margin-bottom:8px}
> .img{width:100%;aspect-ratio:8/5;display:block;image-rendering:pixelated;border-radius:6px;background:var(--surface-0)}
> .t{font-size:13px;color:var(--text-secondary);margin-top:8px;line-height:1.6;min-height:42px}
> .t b{font-weight:500;color:var(--text-primary)}
> .ctl{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:13px;color:var(--text-secondary);margin:8px 0}
> .seg button{font:inherit;font-size:13px;padding:4px 10px;border:0.5px solid var(--border-strong);background:transparent;color:var(--text-secondary);cursor:pointer}
> .seg button:first-child{border-radius:var(--radius) 0 0 var(--radius)}
> .seg button:last-child{border-radius:0 var(--radius) var(--radius) 0}
> .seg button+button{border-left:none}
> .seg button.on{background:var(--bg-accent);color:var(--text-accent)}
> #run{font:inherit;font-size:13px;padding:5px 14px;border-radius:var(--radius);border:0.5px solid var(--border-strong);background:transparent;color:var(--text-primary);cursor:pointer}
> #verdict{font-size:14px;color:var(--text-primary);margin:6px 0}
> </style>
> <h2 class="sr-only">Interactive model comparing a 6-core CPU and a GTX 1080 GPU rendering the same distance field, with precision, resolution and field complexity controls, showing per-pixel cost, warp divergence and launch overhead.</h2>
> <div class="ctl"><span style="min-width:110px">Precision</span><span class="seg" id="prec"><button data-v="32" class="on">float32</button><button data-v="64">float64</button></span></div>
> <div class="ctl"><span style="min-width:110px">Points (pixels)</span><span class="seg" id="res"><button data-v="0">24×15</button><button data-v="1" class="on">96×60</button><button data-v="2">192×120</button></span></div>
> <div class="ctl"><span style="min-width:110px">Faces in the part</span><input type="range" id="faces" min="0" max="1" step="0.01" value="0.35" style="flex:1"><span id="fv" style="min-width:48px"></span></div>
> <div class="ctl"><span style="min-width:110px">Show</span><span class="seg" id="view"><button data-v="img" class="on">result</button><button data-v="heat">cost per point</button></span><button id="run">Run again</button></div>
> <div id="verdict"></div>
> <div class="row">
> <div class="pane"><h3>CPU, i7-8700K</h3><p class="sub" id="csub"></p><canvas class="chip" id="cc"></canvas><canvas class="img" id="ci"></canvas><div class="t" id="ct"></div></div>
> <div class="pane"><h3>GPU, GTX 1080</h3><p class="sub" id="gsub"></p><canvas class="chip" id="gc"></canvas><canvas class="img" id="gi"></canvas><div class="t" id="gt"></div></div>
> </div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary)">
> <span><span style="display:inline-block;width:12px;height:12px;background:#EF9F27;vertical-align:middle;border-radius:2px"></span> being computed now</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#5DCAA5;vertical-align:middle;border-radius:2px"></span> done</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#D85A30;vertical-align:middle;border-radius:2px"></span> cost view: more ray steps</span>
> <span>Modelled from peak specs, not measured. Animation is slowed down to the same scale for both.</span>
> </div>
> <script>
> const dark=(document.documentElement.dataset.mode||(matchMedia('(prefers-color-scheme: dark)').matches?'dark':'light'))==='dark';
> const RES=[[24,15],[96,60],[192,120]];
> const SPEC={cpu:{32:0.82e12,64:0.41e12,cores:6,w:{32:8,64:4}},gpu:{32:8.9e12,64:0.28e12,lanes:2560,warp:32}};
> const st={prec:32,res:1,faces:0.35,view:'img'};
> const cache={};
> function sdBox(x,y,z){const qx=Math.abs(x)-1.6,qy=Math.abs(y)-.25,qz=Math.abs(z)-1;return Math.hypot(Math.max(qx,0),Math.max(qy,0),Math.max(qz,0))+Math.min(Math.max(qx,qy,qz),0);}
> function f(x,y,z){return Math.max(sdBox(x,y,z),.45-Math.hypot(x-.4,z));}
> function render(W,H){if(cache[W])return cache[W];const yaw=.65,pi=.55,cp=Math.cos(pi);const ro=[5.4*cp*Math.sin(yaw),5.4*Math.sin(pi),5.4*cp*Math.cos(yaw)];
>  const n=v=>{const l=Math.hypot(...v);return v.map(a=>a/l);},cr=(a,c)=>[a[1]*c[2]-a[2]*c[1],a[2]*c[0]-a[0]*c[2],a[0]*c[1]-a[1]*c[0]];
>  const fw=n(ro.map(a=>-a)),r=n(cr(fw,[0,1,0])),u=cr(r,fw),L=n([.5,.9,.4]);
>  const steps=new Uint16Array(W*H),shade=new Float32Array(W*H);
>  for(let j=0;j<H;j++)for(let i=0;i<W;i++){const ux=(i+.5-W/2)/H*1.25,uy=(H/2-j-.5)/H*1.25;const rd=n([0,1,2].map(k=>fw[k]*1.9+ux*r[k]+uy*u[k]));
>   let t=0,s=0,hit=false;for(;s<90;s++){const p=[ro[0]+rd[0]*t,ro[1]+rd[1]*t,ro[2]+rd[2]*t];const d=f(...p);if(d<.001*t){hit=true;break;}t+=d;if(t>12)break;}
>   const k=j*W+i;steps[k]=s+1;
>   if(hit){const p=[ro[0]+rd[0]*t,ro[1]+rd[1]*t,ro[2]+rd[2]*t],e=1e-3;const g=n([f(p[0]+e,p[1],p[2])-f(p[0]-e,p[1],p[2]),f(p[0],p[1]+e,p[2])-f(p[0],p[1]-e,p[2]),f(p[0],p[1],p[2]+e)-f(p[0],p[1],p[2]-e)]);shade[k]=.5+.5*Math.max(0,g[0]*L[0]+g[1]*L[1]+g[2]*L[2]);}else shade[k]=-1;}
>  let mx=0;steps.forEach(v=>{if(v>mx)mx=v;});return cache[W]={W,H,steps,shade,mx};}
> function facesN(){return Math.round(Math.pow(10,st.faces*Math.log10(5000)))||1;}
> function flopPerEval(){const F=Math.max(2,facesN());return 30*(1+4*Math.log2(F));}
> function schedule(R){const {W,H,steps}=R,N=W*H,fl=flopPerEval(),P=st.prec;
>  const C={start:new Float64Array(N),end:new Float64Array(N),groups:[]};const w=SPEC.cpu.w[P],laneC=SPEC.cpu[P]/(SPEC.cpu.cores*w);
>  const free=new Array(SPEC.cpu.cores).fill(2e-6);let cpuWork=0;
>  for(let j=0;j<H;j++)for(let i=0;i<W;i+=w){let m=0;const idx=[];for(let k=i;k<Math.min(i+w,W);k++){idx.push(j*W+k);m=Math.max(m,steps[j*W+k]);cpuWork+=steps[j*W+k];}
>   let c=0;for(let q=1;q<free.length;q++)if(free[q]<free[c])c=q;const t0=free[c],t1=t0+m*fl/laneC;free[c]=t1;idx.forEach(k=>{C.start[k]=t0;C.end[k]=t1;});C.groups.push({c,t0,t1});}
>  C.T=Math.max(...free);
>  const G={start:new Float64Array(N),end:new Float64Array(N),groups:[]};const slots=SPEC.gpu.lanes/32,laneG=SPEC.gpu[P]/SPEC.gpu.lanes;
>  const ovh=10e-6+(N*16)/12e9;const gfree=new Array(slots).fill(ovh);let used=0,paid=0;
>  for(let tj=0;tj<H;tj+=4)for(let ti=0;ti<W;ti+=8){let m=0;const idx=[];for(let j=tj;j<Math.min(tj+4,H);j++)for(let i=ti;i<Math.min(ti+8,W);i++){idx.push(j*W+i);m=Math.max(m,steps[j*W+i]);used+=steps[j*W+i];}
>   paid+=m*32;let s=0;for(let q=1;q<slots;q++)if(gfree[q]<gfree[s])s=q;const t0=gfree[s],t1=t0+m*fl/laneG;gfree[s]=t1;idx.forEach(k=>{G.start[k]=t0;G.end[k]=t1;});G.groups.push({c:s,t0,t1});}
>  G.T=Math.max(...gfree);G.ovh=ovh;G.eff=used/paid;C.evals=cpuWork;return {C,G};}
> const fmt=s=>s<1e-3?(s*1e6).toFixed(s<1e-5?1:0)+' µs':(s*1e3).toFixed(s<1e-2?2:1)+' ms';
> let R,S,t0=0,dur=5000,raf=0;
> function colDone(k,steps){if(st.view==='heat'){const a=steps[k]/R.mx;return [Math.round(250-30*a),Math.round(199-130*a),Math.round(117-70*a)];}
>  const s=R.shade[k];if(s<0)return dark?[44,44,42]:[241,239,232];return dark?[Math.round(30+60*s),Math.round(110+90*s),Math.round(85+75*s)]:[Math.round(60+100*s),Math.round(140+80*s),Math.round(115+80*s)];}
> function drawImg(cv,X,now){const {W,H,steps}=R;if(cv.width!==W){cv.width=W;cv.height=H;}const ctx=cv.getContext('2d');const id=ctx.createImageData(W,H),p=id.data;const pend=dark?[60,60,58]:[211,209,199];
>  for(let k=0;k<W*H;k++){let c;if(now>=X.end[k])c=colDone(k,steps);else if(now>=X.start[k])c=[239,159,39];else c=pend;p[k*4]=c[0];p[k*4+1]=c[1];p[k*4+2]=c[2];p[k*4+3]=255;}ctx.putImageData(id,0,0);}
> function drawChip(cv,X,now,n,cols,lanes){const dpr=window.devicePixelRatio||1,Wc=cv.clientWidth,Hc=cv.clientHeight;if(cv.width!==Math.round(Wc*dpr)){cv.width=Math.round(Wc*dpr);cv.height=Math.round(Hc*dpr);}
>  const ctx=cv.getContext('2d');ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,Wc,Hc);const busy=new Uint8Array(n);X.groups.forEach(g=>{if(now>=g.t0&&now<g.t1)busy[g.c]=1;});
>  const rows=Math.ceil(n/cols),gap=n>20?2:6,bw=(Wc-gap*(cols-1))/cols,bh=(Hc-gap*(rows-1))/rows;
>  for(let q=0;q<n;q++){const x=(q%cols)*(bw+gap),y=Math.floor(q/cols)*(bh+gap);ctx.fillStyle=busy[q]?'#EF9F27':(dark?'#444441':'#D3D1C7');ctx.fillRect(x,y,bw,bh);
>   if(lanes&&bw>30){ctx.fillStyle=busy[q]?'#854F0B':(dark?'#5F5E5A':'#B4B2A9');for(let l=0;l<lanes;l++)ctx.fillRect(x+4+l*((bw-8)/lanes),y+bh-8,(bw-8)/lanes-2,4);}}}
> function frame(ts){const now=Math.min(1,(ts-t0)/dur)*Math.max(S.C.T,S.G.T);
>  drawImg(document.getElementById('ci'),S.C,now);drawImg(document.getElementById('gi'),S.G,now);
>  drawChip(document.getElementById('cc'),S.C,now,6,6,SPEC.cpu.w[st.prec]);drawChip(document.getElementById('gc'),S.G,now,80,20,0);
>  const cd=now>=S.C.T,gd=now>=S.G.T,gl=now<S.G.ovh;
>  document.getElementById('ct').innerHTML=`<b>${cd?'Done in '+fmt(S.C.T):'Working… '+fmt(now)}</b><br>6 cores each take ${SPEC.cpu.w[st.prec]} neighbouring points at a time. Few workers, each fast and flexible.`;
>  document.getElementById('gt').innerHTML=`<b>${gd?'Done in '+fmt(S.G.T):gl?'Launching and copying… '+fmt(now):'Working… '+fmt(now)}</b><br>Launch and copy overhead ${fmt(S.G.ovh)}. Warps of 32 points move in lockstep: ${Math.round(S.G.eff*100)}% of lane work is useful, the rest is waiting for the slowest ray in the warp.`;
>  if(ts-t0<dur)raf=requestAnimationFrame(frame);}
> function run(){R=render(...RES[st.res]);S=schedule(R);
>  document.getElementById('fv').textContent=facesN().toLocaleString();
>  document.getElementById('csub').textContent=`6 cores × ${SPEC.cpu.w[st.prec]} SIMD lanes · ${(SPEC.cpu[st.prec]/1e12).toFixed(2)} TFLOPS peak in float${st.prec}`;
>  document.getElementById('gsub').textContent=`2,560 lanes = 80 warps × 32 · ${(SPEC.gpu[st.prec]/1e12).toFixed(2)} TFLOPS peak in float${st.prec}${st.prec==64?' (1/32 rate)':''}`;
>  const sp=S.C.T/S.G.T;document.getElementById('verdict').innerHTML=sp>=1?`GPU is <b style="font-weight:500">${sp.toFixed(1)}× faster</b> on ${(R.W*R.H).toLocaleString()} points, ${facesN().toLocaleString()} faces, float${st.prec}.`:`CPU is <b style="font-weight:500">${(1/sp).toFixed(1)}× faster</b> on ${(R.W*R.H).toLocaleString()} points, ${facesN().toLocaleString()} faces, float${st.prec}.`;
>  cancelAnimationFrame(raf);t0=performance.now();raf=requestAnimationFrame(frame);}
> function seg(id,key,num){document.querySelectorAll('#'+id+' button').forEach(b=>b.addEventListener('click',()=>{document.querySelectorAll('#'+id+' button').forEach(x=>x.classList.remove('on'));b.classList.add('on');st[key]=num?+b.dataset.v:b.dataset.v;if(key==='view'){cancelAnimationFrame(raf);frame(t0+dur);}else run();}));}
> seg('prec','prec',true);seg('res','res',true);seg('view','view',false);
> document.getElementById('faces').addEventListener('input',e=>{st.faces=+e.target.value;run();});
> document.getElementById('run').addEventListener('click',run);
> run();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips: with [[interactivesw07-brep-pipeline.html]], [[interactivesw08-brep-vs-field.html]], [[interactivesw09-gpu-generations.html]], [[interactivesw10-two-chip-race.html]]
<!-- context:end -->

## Connections
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[GPU launch and copy overhead decides small jobs]] - `references` [EXTRACTED]
- [[Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs]] - `references` [EXTRACTED]
- [[Part two CPU versus GPU (w06 to w10)]] - `references` [EXTRACTED]
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - `references` [EXTRACTED]
- [[imgcpu-gpu.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages