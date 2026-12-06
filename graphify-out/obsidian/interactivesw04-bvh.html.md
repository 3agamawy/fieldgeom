---
source_file: "docs/interactives/w04-bvh.html"
type: "document"
community: "Exchange-File Records"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# interactives/w04-bvh.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w04-bvh.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w04-bvh.html) · 56 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (56 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>BVH</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> #info{font-size:13px;color:var(--text-secondary);line-height:1.7;margin-top:6px}
> #info b{font-weight:500;color:var(--text-primary)}
> </style>
> <h2 class="sr-only">Interactive bounding volume hierarchy: faces of a plate with a hole are grouped into nested boxes; a probe point opens only boxes that could contain a closer face and skips the rest.</h2>
> <svg id="s" viewBox="0 0 680 320" width="100%" style="cursor:crosshair;touch-action:none">
> <g id="boxes"></g><g id="faces"></g><g id="pr"></g>
> </svg>
> <div id="info"></div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:4px">
> <span><span style="display:inline-block;width:14px;height:3px;background:#7F77DD;vertical-align:middle"></span> face measured</span>
> <span><span style="display:inline-block;width:14px;height:3px;background:var(--border-strong);vertical-align:middle"></span> face skipped</span>
> <span><span style="display:inline-block;width:14px;height:10px;border:1px dashed #EF9F27;vertical-align:middle"></span> box opened</span>
> <span><span style="display:inline-block;width:14px;height:10px;border:0.5px solid var(--border-strong);vertical-align:middle"></span> box skipped</span>
> <span><span style="display:inline-block;width:14px;height:3px;background:#EF9F27;vertical-align:middle"></span> closest face</span>
> </div>
> <script>
> const F=[];
> const X0=120,X1=560,Y0=50,Y1=270,N=8;
> function addSeg(a,b){F.push({a,b});}
> for(let i=0;i<N;i++){addSeg([X0+(X1-X0)*i/N,Y0],[X0+(X1-X0)*(i+1)/N,Y0]);addSeg([X0+(X1-X0)*(i+1)/N,Y1],[X0+(X1-X0)*i/N,Y1]);}
> for(let i=0;i<4;i++){addSeg([X1,Y0+(Y1-Y0)*i/4],[X1,Y0+(Y1-Y0)*(i+1)/4]);addSeg([X0,Y0+(Y1-Y0)*(i+1)/4],[X0,Y0+(Y1-Y0)*i/4]);}
> const cx=430,cy=160,r=55;
> for(let i=0;i<8;i++){const t0=i/8*2*Math.PI,t1=(i+1)/8*2*Math.PI;addSeg([cx+r*Math.cos(t0),cy+r*Math.sin(t0)],[cx+r*Math.cos(t1),cy+r*Math.sin(t1)]);}
> F.forEach((f,i)=>{f.id=i;f.bb=[Math.min(f.a[0],f.b[0]),Math.min(f.a[1],f.b[1]),Math.max(f.a[0],f.b[0]),Math.max(f.a[1],f.b[1])];f.c=[(f.a[0]+f.b[0])/2,(f.a[1]+f.b[1])/2];});
> function bbOf(list){return list.reduce((m,f)=>[Math.min(m[0],f.bb[0]),Math.min(m[1],f.bb[1]),Math.max(m[2],f.bb[2]),Math.max(m[3],f.bb[3])],[1e9,1e9,-1e9,-1e9]);}
> const nodes=[];
> function build(list,depth){const bb=bbOf(list);const node={bb,depth,id:nodes.length};nodes.push(node);
>  if(list.length<=4){node.faces=list;return node;}
>  const ax=(bb[2]-bb[0])>=(bb[3]-bb[1])?0:1;list.sort((p,q)=>p.c[ax]-q.c[ax]);const m=list.length>>1;
>  node.kids=[build(list.slice(0,m),depth+1),build(list.slice(m),depth+1)];return node;}
> const root=build(F.slice(),0);
> function boxD(p,b){const dx=Math.max(b[0]-p.x,0,p.x-b[2]),dy=Math.max(b[1]-p.y,0,p.y-b[3]);return Math.hypot(dx,dy);}
> function segD(p,f){const ax=f.a[0],ay=f.a[1],dx=f.b[0]-ax,dy=f.b[1]-ay;let t=((p.x-ax)*dx+(p.y-ay)*dy)/(dx*dx+dy*dy);t=Math.max(0,Math.min(1,t));const q={x:ax+t*dx,y:ay+t*dy};return {d:Math.hypot(p.x-q.x,p.y-q.y),q};}
> function query(p){let best={d:Infinity},opened=new Set(),measured=new Set();
>  const visit=n=>{if(boxD(p,n.bb)>best.d)return;opened.add(n.id);
>   if(n.faces){n.faces.forEach(f=>{measured.add(f.id);const r=segD(p,f);if(r.d<best.d)best={d:r.d,q:r.q,f};});return;}
>   const k=n.kids.slice().sort((u,v)=>boxD(p,u.bb)-boxD(p,v.bb));k.forEach(visit);};
>  visit(root);return {best,opened,measured};}
> function draw(p){const {best,opened,measured}=query(p);
>  let bh='';nodes.forEach(n=>{if(n.depth===0)return;const pad=10-n.depth*2,b=n.bb,o=opened.has(n.id);
>   bh+=`<rect x="${b[0]-pad}" y="${b[1]-pad}" width="${b[2]-b[0]+2*pad}" height="${b[3]-b[1]+2*pad}" rx="4" fill="${o?'#EF9F27':'none'}" fill-opacity="${o?0.06:0}" stroke="${o?'#EF9F27':'var(--border-strong)'}" stroke-width="${o?1:0.5}" ${o?'stroke-dasharray="5 4"':''} opacity="${o?1:0.6}"/>`;});
>  document.getElementById('boxes').innerHTML=bh;
>  let fh='';F.forEach(f=>{const m=measured.has(f.id),w=best.f===f;fh+=`<line x1="${f.a[0]}" y1="${f.a[1]}" x2="${f.b[0]}" y2="${f.b[1]}" stroke="${w?'#EF9F27':m?'#7F77DD':'var(--border-strong)'}" stroke-width="${w?4:m?3:1.5}" stroke-linecap="round"/>`;});
>  document.getElementById('faces').innerHTML=fh;
>  document.getElementById('pr').innerHTML=`<line x1="${p.x}" y1="${p.y}" x2="${best.q.x}" y2="${best.q.y}" stroke="#EF9F27" stroke-width="2"/><circle cx="${p.x}" cy="${p.y}" r="${best.d}" fill="none" stroke="#EF9F27" stroke-width="1" stroke-dasharray="3 4" opacity=".7"/><circle cx="${p.x}" cy="${p.y}" r="5" fill="var(--text-primary)"/>`;
>  const boxes=nodes.length-1;
>  document.getElementById('info').innerHTML=`<b>Measured ${measured.size} of ${F.length} faces</b> and opened ${opened.size-1} of ${boxes} boxes. Every skipped box is farther away than the closest face already found (the dashed circle), so nothing inside it can win. The answer is exactly the same as measuring all ${F.length}.`;}
> const s=document.getElementById('s');
> function mv(e){const b=s.getBoundingClientRect();draw({x:(e.clientX-b.left)/b.width*680,y:(e.clientY-b.top)/b.height*320});}
> s.addEventListener('pointermove',mv);s.addEventListener('pointerdown',mv);
> draw({x:250,y:110});
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D: with [[interactivesw01-stack.html]], [[interactivesw02-plate-2d.html]], [[interactivesw03-face-set.html]], [[interactivesw05-plate-3d.html]]
<!-- context:end -->

## Connections
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - `references` [EXTRACTED]
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - `references` [EXTRACTED]
- [[Part one B-rep versus field (w01 to w05)]] - `references` [EXTRACTED]
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - `references` [EXTRACTED]
- [[imgbvh.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Exchange-File_Records