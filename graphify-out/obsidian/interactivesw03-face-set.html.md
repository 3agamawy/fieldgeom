---
source_file: "docs/interactives/w03-face-set.html"
type: "document"
community: "Exchange-File Records"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# interactives/w03-face-set.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w03-face-set.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w03-face-set.html) · 80 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (80 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Face-set leaf</title><script src="shim.js"></script></head><body>
> <style>
> .fs{display:flex;flex-wrap:wrap;gap:16px;align-items:flex-start;padding:.5rem 0}
> .fs svg{flex:1 1 360px;max-width:420px}
> .tbl{flex:1 1 220px;font-size:13px;color:var(--text-secondary)}
> .tbl table{width:100%;border-collapse:collapse}
> .tbl td,.tbl th{padding:5px 6px;text-align:left;border-bottom:0.5px solid var(--border);font-weight:400}
> .tbl th{color:var(--text-muted);font-size:12px}
> .tbl tr.win td{background:var(--bg-warning);color:var(--text-warning)}
> .res{margin-top:10px;line-height:1.7}
> .res b{font-weight:500;color:var(--text-primary)}
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> </style>
> <h2 class="sr-only">Interactive face set leaf: a plate with a hole made of five faces; the probe point measures distance to every face, picks the smallest, and uses the normal at the closest point to decide inside or outside.</h2>
> <div class="fs">
> <svg id="s" viewBox="0 0 400 280" style="cursor:crosshair;touch-action:none">
> <defs><marker id="arrow" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse"><path d="M2 1L8 5L2 9" fill="none" stroke="context-stroke" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/></marker></defs>
> <path d="M60 40H340V240H60Z M280 140A40 40 0 1 0 200 140A40 40 0 1 0 280 140Z" fill="#9FE1CB" fill-opacity=".35" fill-rule="evenodd"/>
> <g id="cand"></g>
> <g fill="none" stroke-width="3" stroke-linecap="round">
> <line x1="60" y1="40" x2="340" y2="40" stroke="#7F77DD"/>
> <line x1="340" y1="40" x2="340" y2="240" stroke="#7F77DD"/>
> <line x1="340" y1="240" x2="60" y2="240" stroke="#7F77DD"/>
> <line x1="60" y1="240" x2="60" y2="40" stroke="#7F77DD"/>
> <circle cx="240" cy="140" r="40" stroke="#D85A30"/>
> </g>
> <text class="ts" x="200" y="30" text-anchor="middle" style="font-size:12px;fill:var(--text-secondary)">F1 plane</text>
> <text class="ts" x="350" y="144" style="font-size:12px;fill:var(--text-secondary)">F2</text>
> <text class="ts" x="200" y="260" text-anchor="middle" style="font-size:12px;fill:var(--text-secondary)">F3 plane</text>
> <text class="ts" x="30" y="144" style="font-size:12px;fill:var(--text-secondary)">F4</text>
> <text class="ts" x="240" y="144" text-anchor="middle" style="font-size:12px;fill:var(--text-secondary)">F5 cylinder</text>
> <g id="win"></g>
> </svg>
> <div class="tbl">
> <table><thead><tr><th>Face (from STEP)</th><th>Surface</th><th>Distance</th></tr></thead><tbody id="tb"></tbody></table>
> <div class="res" id="res"></div>
> </div>
> </div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary)">
> <span><span style="display:inline-block;width:14px;height:0;border-top:1px dashed var(--text-muted);vertical-align:middle"></span> distance to each face</span>
> <span><span style="display:inline-block;width:14px;height:3px;background:#EF9F27;vertical-align:middle"></span> closest face wins</span>
> <span><span style="display:inline-block;width:14px;height:3px;background:#1D9E75;vertical-align:middle"></span> outward normal at closest point</span>
> <span><span style="display:inline-block;width:14px;height:8px;background:rgba(29,158,117,.35);vertical-align:middle"></span> solid</span>
> </div>
> <script>
> const C={x:240,y:140},R=40;
> const segs=[
>  {id:'F1',t:'plane',a:[60,40],b:[340,40],n:[0,-1]},
>  {id:'F2',t:'plane',a:[340,40],b:[340,240],n:[1,0]},
>  {id:'F3',t:'plane',a:[340,240],b:[60,240],n:[0,1]},
>  {id:'F4',t:'plane',a:[60,240],b:[60,40],n:[-1,0]}];
> function segQ(p,s){const ax=s.a[0],ay=s.a[1],dx=s.b[0]-ax,dy=s.b[1]-ay;let t=((p.x-ax)*dx+(p.y-ay)*dy)/(dx*dx+dy*dy);let end=null;if(t<=0){t=0;end='a';}else if(t>=1){t=1;end='b';}return {q:{x:ax+t*dx,y:ay+t*dy},end};}
> function adjN(i,end){const j=end==='a'?(i+3)%4:(i+1)%4;return [segs[i].n[0]+segs[j].n[0],segs[i].n[1]+segs[j].n[1]];}
> function ln(x1,y1,x2,y2,a){return `<line x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}" ${a}/>`;}
> function upd(p){
>  const res=[];
>  segs.forEach((s,i)=>{const r=segQ(p,s);const d=Math.hypot(p.x-r.q.x,p.y-r.q.y);const n=r.end?adjN(i,r.end):s.n;res.push({id:s.id,t:s.t,q:r.q,d,n,corner:!!r.end});});
>  const vx=p.x-C.x,vy=p.y-C.y,L=Math.hypot(vx,vy)||1e-9;const qc={x:C.x+R*vx/L,y:C.y+R*vy/L};
>  res.push({id:'F5',t:'cylinder',q:qc,d:Math.abs(L-R),n:[-vx/L,-vy/L],corner:false});
>  let w=res.reduce((a,b)=>b.d<a.d?b:a);
>  let c='';res.forEach(r=>{if(r!==w)c+=ln(p.x,p.y,r.q.x,r.q.y,'stroke="var(--text-muted)" stroke-width="1" stroke-dasharray="4 4" opacity=".7"')+`<circle cx="${r.q.x}" cy="${r.q.y}" r="2.5" fill="var(--text-muted)"/>`;});
>  document.getElementById('cand').innerHTML=c;
>  const nl=Math.hypot(w.n[0],w.n[1])||1,nx=w.n[0]/nl,ny=w.n[1]/nl;
>  const dot=(p.x-w.q.x)*nx+(p.y-w.q.y)*ny,inside=dot<0,sd=inside?-w.d:w.d;
>  document.getElementById('win').innerHTML=
>   ln(p.x,p.y,w.q.x,w.q.y,'stroke="#EF9F27" stroke-width="2.5"')+
>   ln(w.q.x,w.q.y,w.q.x+nx*28,w.q.y+ny*28,'stroke="#1D9E75" stroke-width="2" marker-end="url(#arrow)"')+
>   `<circle cx="${w.q.x}" cy="${w.q.y}" r="4" fill="#EF9F27"/><circle cx="${p.x}" cy="${p.y}" r="5" fill="var(--text-primary)"/>`;
>  document.getElementById('tb').innerHTML=res.map(r=>`<tr class="${r===w?'win':''}"><td>${r.id}</td><td>${r.t}</td><td>${r.d.toFixed(1)}</td></tr>`).join('');
>  document.getElementById('res').innerHTML=
>   `<b>Smallest: ${w.id} at ${w.d.toFixed(1)} mm</b>${w.corner?' (closest point is a corner, so the normal is the sum of both faces\' normals)':''}<br>`+
>   `Normal points ${inside?'away from':'toward'} the probe, so the probe is <b>${inside?'inside':'outside'}</b><br>`+
>   `<b>f(p) = ${sd>0?'+':''}${sd.toFixed(1)} mm</b>, from face ${w.id}`;
> }
> const s=document.getElementById('s');
> function mv(e){const b=s.getBoundingClientRect();upd({x:(e.clientX-b.left)/b.width*400,y:(e.clientY-b.top)/b.height*280});}
> s.addEventListener('pointermove',mv);s.addEventListener('pointerdown',mv);
> upd({x:150,y:95});
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D: with [[interactivesw01-stack.html]], [[interactivesw02-plate-2d.html]], [[interactivesw04-bvh.html]], [[interactivesw05-plate-3d.html]]
<!-- context:end -->

## Connections
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Every answer names the STEP face that produced it]] - `references` [EXTRACTED]
- [[Part one B-rep versus field (w01 to w05)]] - `references` [EXTRACTED]
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - `references` [EXTRACTED]
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - `references` [EXTRACTED]
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - `references` [EXTRACTED]
- [[imgface-set.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Exchange-File_Records