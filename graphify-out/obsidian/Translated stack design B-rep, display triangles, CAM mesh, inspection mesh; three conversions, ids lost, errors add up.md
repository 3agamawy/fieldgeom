---
source_file: "docs/interactives/w11-whole-stack.html"
type: "concept"
community: "Explainer Pages"
location: "L48"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Translated stack: design B-rep, display triangles, CAM mesh, inspection mesh; three conversions, ids lost, errors add up

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]] · [docs/interactives/w11-whole-stack.html:48-72](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w11-whole-stack.html:48)

```html
const LS=[
 {id:'d',nm:'Design',s:'CAD kernel',rep:'B-rep',c:P.brep},
 {conv:'tessellate for display',err:0.01,t:2},
 {id:'v',nm:'View',s:'renderer',rep:'triangles',c:P.mesh},
 {conv:'export mesh to CAM',err:0.005,t:6},
 {id:'m',nm:'Machine',s:'CAM toolpaths',rep:'CAM mesh',c:P.mesh},
 {conv:'export STL for inspection',err:0.01,t:3},
 {id:'i',nm:'Inspect',s:'scan vs nominal',rep:'mesh + point cloud',c:P.cloud}];
const RS=[{id:'v',nm:'View',s:'ray-march + brick cache',q:'renders f = 0'},{id:'m',nm:'Machine',s:'toolpaths, engagement',q:'offsets f by tool radius'},{id:'i',nm:'Inspect',s:'scan vs nominal',q:'evaluates f at scan points'}];
function card(o,side){return `<div class="card" id="${side}${o.id}"><span class="dot"></span><div class="nm">${o.nm}<span>${o.s}</span></div>${o.q?`<span class="q">${o.q}</span>`:pill(o.rep,o.c)}</div>`;}
function build(){
 document.getElementById('L').innerHTML=LS.map(o=>o.conv?`<div class="conv">↓ ${o.conv} · <b>±${o.err} mm</b>, ids lost</div>`:card(o,'L')).join('');
 document.getElementById('R').innerHTML=`<div class="hub" id="Rd"><span class="dot"></span><div class="nm">Design: the field graph<span>one source · face ids · error bound</span></div>${pill('field',P.field)}</div><div class="spokes">${RS.map(o=>card(o,'R')).join('')}</div>`;
 metrics();}
const errL=0.001+LS.filter(o=>o.conv).reduce((a,o)=>a+o.err,0),errR=0.002;
function metrics(){const w=v=>Math.max(4,v/errL*180);
 document.getElementById('mL').innerHTML=`<b>4</b> copies of the geometry · <b>3</b> translations<br>Error stack <span class="bar" style="width:${w(errL)}px;background:#D85A30"></span><b>±${errL.toFixed(3)} mm</b>, unbounded in places<br>Face identity: <b>lost at the first export</b>`;
 document.getElementById('mR').innerHTML=`<b>1</b> copy of the geometry · <b>0</b> translations after import<br>Error stack <span class="bar" style="width:${w(errR)}px;background:#1D9E75"></span><b>±${errR.toFixed(3)} mm</b>, certified on every answer<br>Face identity: <b>kept on every result</b>`;}
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
const $=id=>document.getElementById(id);
let busy=false;
function lock(v){busy=v;['bEdit','bTrace','bReset'].forEach(b=>$(b).disabled=v);}
async function edit(){if(busy)return;lock(true);build();$('verdict').innerHTML='';
 $('logL').innerHTML='<b>Hole radius 4.5 → 5 mm</b> in the CAD model.';$('logR').innerHTML='<b>Hole radius 4.5 → 5 mm</b>: one number in the graph.';
 $('Ld').classList.add('work');$('Rd').classList.add('work');await sleep(500);$('Ld').classList.remove('work');$('Rd').classList.remove('work');
```
<!-- context:end -->

## Connections
- [[Field throughout view, machining and inspection all query the one field graph, which keeps face ids and the error bound]] - `conceptually_related_to` [EXTRACTED]
- [[interactivesw11-whole-stack.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages