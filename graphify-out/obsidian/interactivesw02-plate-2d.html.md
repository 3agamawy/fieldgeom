---
source_file: "docs/interactives/w02-plate-2d.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w02-plate-2d.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w02-plate-2d.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w02-plate-2d.html) · 109 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (109 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Plate with a hole, 2D</title><script src="shim.js"></script></head><body>
> <style>
> .wrap{display:flex;flex-wrap:wrap;gap:16px;padding:.5rem 0}
> .pane{flex:1 1 300px;max-width:330px;border:0.5px solid var(--border);border-radius:12px;padding:12px}
> .pane h3{margin:0 0 2px;font-size:16px}
> .sub{font-size:13px;color:var(--text-secondary);margin:0 0 8px}
> .read{font-size:13px;color:var(--text-secondary);line-height:1.6;margin-top:6px;min-height:42px}
> .read b{font-weight:500;color:var(--text-primary)}
> .ctl{display:flex;align-items:center;gap:10px;font-size:13px;color:var(--text-secondary);margin:6px 0}
> .ctl input{flex:1}
> .flash{animation:fl .6s}
> @keyframes fl{0%{background:var(--bg-warning)}100%{background:transparent}}
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> </style>
> <h2 class="sr-only">The same plate with a hole modelled as a B-rep (edges and faces that must be re-trimmed) and as a signed distance field (one function, booleans as max), with sliders and a hover probe.</h2>
> <div class="wrap">
> <div class="pane">
> <h3>B-rep (Parasolid, Open CASCADE)</h3>
> <p class="sub">The part is a graph of faces, edges and vertices</p>
> <svg id="bsvg" viewBox="0 0 300 220" width="100%" style="max-width:300px;display:block">
> <path id="face" fill="#CECBF6" fill-opacity=".45" fill-rule="evenodd" stroke="none"/>
> <g id="edges" fill="none" stroke-width="2.5" stroke-linecap="round"></g>
> <g id="verts"></g>
> </svg>
> <div class="read" id="bread"></div>
> </div>
> <div class="pane">
> <h3>Field (fieldgeom)</h3>
> <p class="sub">The part is one function: distance to the surface</p>
> <canvas id="cv" width="600" height="440" style="width:100%;max-width:300px;display:block;cursor:crosshair"></canvas>
> <div class="read" id="fread"></div>
> </div>
> </div>
> <div class="ctl"><span style="min-width:96px">Hole position</span><input type="range" id="cx" min="110" max="300" value="160"><span id="cxv" style="min-width:24px"></span></div>
> <div class="ctl"><span style="min-width:96px">Hole radius</span><input type="range" id="r" min="15" max="60" value="35"><span id="rv" style="min-width:24px"></span></div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:6px">
> <span><span style="display:inline-block;width:14px;height:3px;background:#7F77DD;vertical-align:middle"></span> line edge</span>
> <span><span style="display:inline-block;width:14px;height:3px;background:#D85A30;vertical-align:middle"></span> circle / arc edge</span>
> <span><span style="display:inline-block;width:8px;height:8px;border-radius:50%;background:var(--text-primary);vertical-align:middle"></span> vertex</span>
> <span><span style="display:inline-block;width:14px;height:8px;background:rgba(29,158,117,.55);vertical-align:middle"></span> inside (d &lt; 0)</span>
> <span>iso-lines every 10 mm</span>
> </div>
> <script>
> const X0=40,X1=260,Y0=40,Y1=180,CY=110;
> const cxI=document.getElementById('cx'),rI=document.getElementById('r');
> const cv=document.getElementById('cv'),ctx=cv.getContext('2d');
> let probe={x:215,y:62},img=null,lastTopo='';
> const dark=(document.documentElement.dataset.mode||(matchMedia('(prefers-color-scheme: dark)').matches?'dark':'light'))==='dark';
> function sdBox(x,y){const dx=Math.abs(x-150)-110,dy=Math.abs(y-110)-70;const ox=Math.max(dx,0),oy=Math.max(dy,0);return Math.hypot(ox,oy)+Math.min(Math.max(dx,dy),0);}
> function sd(x,y,cx,r){const b=sdBox(x,y),h=r-Math.hypot(x-cx,y-CY);return {d:Math.max(b,h),win:b>=h?'box':'hole'};}
> function line(a,b,c,d){return `<line x1="${a}" y1="${b}" x2="${c}" y2="${d}" stroke="#7F77DD"/>`;}
> function dot(x,y){return `<circle cx="${x}" cy="${y}" r="3.5" fill="var(--text-primary)"/>`;}
> function drawB(cx,r){
>  let e='',v='',face,topo,txt;
>  const box=`M${X0} ${Y0}H${X1}V${Y1}H${X0}Z`;
>  v=dot(X0,Y0)+dot(X1,Y0)+dot(X0,Y1)+dot(X1,Y1);
>  if(cx+r<X1){
>   face=box+` M${cx+r} ${CY}A${r} ${r} 0 1 0 ${cx-r} ${CY}A${r} ${r} 0 1 0 ${cx+r} ${CY}Z`;
>   e=line(X0,Y0,X1,Y0)+line(X1,Y0,X1,Y1)+line(X1,Y1,X0,Y1)+line(X0,Y1,X0,Y0)+`<circle cx="${cx}" cy="${CY}" r="${r}" stroke="#D85A30"/>`;
>   topo='4 lines + 1 circle · 4 vertices · 1 face with 2 loops';
>   txt='Hole inside: the face gets a second loop (an inner boundary).';
>  }else if(cx-r>=X1){
>   face=box;e=line(X0,Y0,X1,Y0)+line(X1,Y0,X1,Y1)+line(X1,Y1,X0,Y1)+line(X0,Y1,X0,Y0);
>   topo='4 lines · 4 vertices · 1 face with 1 loop';
>   txt='Hole misses the plate: nothing to cut.';
>  }else{
>   const dy=Math.sqrt(r*r-(X1-cx)*(X1-cx)),ya=CY-dy,yb=CY+dy,lg=cx<X1?1:0;
>   face=`M${X0} ${Y0}H${X1}V${ya.toFixed(1)}A${r} ${r} 0 ${lg} 0 ${X1} ${yb.toFixed(1)}V${Y1}H${X0}Z`;
>   e=line(X0,Y0,X1,Y0)+line(X1,Y0,X1,ya)+line(X1,yb,X1,Y1)+line(X1,Y1,X0,Y1)+line(X0,Y1,X0,Y0)+`<path d="M${X1} ${ya}A${r} ${r} 0 ${lg} 0 ${X1} ${yb}" stroke="#D85A30"/>`;
>   v+=dot(X1,ya)+dot(X1,yb);
>   topo='5 lines + 1 arc · 6 vertices · 1 face with 1 loop';
>   txt='Hole crosses the edge: intersect, split the edge, trim the circle, re-sew.';
>  }
>  document.getElementById('face').setAttribute('d',face);
>  document.getElementById('edges').innerHTML=e;document.getElementById('verts').innerHTML=v;
>  const br=document.getElementById('bread');
>  br.innerHTML=`<b>${topo}</b><br>${txt}`;
>  if(lastTopo&&lastTopo!==topo){br.classList.remove('flash');void br.offsetWidth;br.classList.add('flash');}
>  lastTopo=topo;
> }
> function drawF(cx,r){
>  const W=600,H=440,id=ctx.createImageData(W,H),p=id.data;
>  const inC=[29,158,117],outC=dark?[180,178,169]:[136,135,128],lnC=dark?[225,245,238]:[8,80,65];
>  for(let j=0;j<H;j++)for(let i=0;i<W;i++){
>   const x=i/2,y=j/2,d=sd(x,y,cx,r).d,k=(j*W+i)*4;
>   const m=((d%10)+10)%10,iso=Math.min(m,10-m)<0.45,zero=Math.abs(d)<0.9;
>   let c,a;
>   if(zero){c=lnC;a=255;}
>   else if(iso){c=d<0?lnC:outC;a=d<0?150:120;}
>   else if(d<0){c=inC;a=Math.min(200,90+(-d)*3);}
>   else{c=outC;a=Math.max(0,40-d*0.6);}
>   p[k]=c[0];p[k+1]=c[1];p[k+2]=c[2];p[k+3]=a;
>  }
>  img=id;drawProbe(cx,r);
> }
> function drawProbe(cx,r){
>  ctx.putImageData(img,0,0);
>  const s=sd(probe.x,probe.y,cx,r),R=Math.abs(s.d)*2;
>  ctx.strokeStyle='#EF9F27';ctx.lineWidth=2;ctx.setLineDash([6,5]);
>  ctx.beginPath();ctx.arc(probe.x*2,probe.y*2,R,0,7);ctx.stroke();ctx.setLineDash([]);
>  ctx.fillStyle='#EF9F27';ctx.beginPath();ctx.arc(probe.x*2,probe.y*2,6,0,7);ctx.fill();
>  const side=s.d<0?'inside':'outside';
>  document.getElementById('fread').innerHTML=`<b>f(p) = max( box(p), &minus;hole(p) )</b><br>Probe: d = ${s.d.toFixed(1)} mm (${side}), decided by the ${s.win} leaf. The dashed circle is empty of surface.`;
> }
> function upd(){const cx=+cxI.value,r=+rI.value;document.getElementById('cxv').textContent=cx;document.getElementById('rv').textContent=r;drawB(cx,r);drawF(cx,r);}
> cv.addEventListener('mousemove',e=>{const b=cv.getBoundingClientRect();probe={x:(e.clientX-b.left)/b.width*300,y:(e.clientY-b.top)/b.height*220};drawProbe(+cxI.value,+rI.value);});
> cxI.oninput=upd;rI.oninput=upd;upd();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D: with [[interactivesw01-stack.html]], [[interactivesw03-face-set.html]], [[interactivesw04-bvh.html]], [[interactivesw05-plate-3d.html]]
<!-- context:end -->

## Connections
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Hover probe the distance, which leaf decided it, and a circle of that radius that holds no surface]] - `references` [EXTRACTED]
- [[Part one B-rep versus field (w01 to w05)]] - `references` [EXTRACTED]
- [[The B-rep side changes topology as the hole moves a second loop inside, or split edge, trimmed arc and six vertices when it crosses the edge]] - `references` [EXTRACTED]
- [[The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[imgplate-2d.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages