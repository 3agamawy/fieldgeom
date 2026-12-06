---
source_file: "docs/interactives/w08-brep-vs-field.html"
type: "concept"
community: "Explainer Pages"
location: "L28"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# Four jobs raced, B-rep kernel on CPU against field on GPU: build the part, edit every hole, measure 1M scan points, redraw one frame

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]] · [docs/interactives/w08-brep-vs-field.html:28-52](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w08-brep-vs-field.html:28)

```html
<div class="ctl"><span style="min-width:90px">Job</span><span class="seg" id="task"><button data-v="make" class="on">Build the part</button><button data-v="edit">Edit every hole</button><button data-v="insp">Measure 1M scan points</button><button data-v="frame">Redraw one frame</button></span></div>
<div class="ctl"><span style="min-width:90px">Holes</span><input type="range" id="n" min="1" max="40" step="1" value="12"><span id="nv" style="min-width:24px"></span><button id="run">Run again</button></div>
<div id="verdict"></div>
<div class="row">
<div class="pane"><h3>B-rep kernel on CPU</h3><p class="sub">Faces, edges, topology · GPU only draws triangles</p><svg id="pb" viewBox="0 0 320 140" width="100%" style="display:block"></svg><div class="stat" id="sb"></div></div>
<div class="pane"><h3>Field on GPU</h3><p class="sub" id="fsub">f = max( box, −hole₁, …, −holeₙ )</p><svg id="pf" viewBox="0 0 320 140" width="100%" style="display:block"></svg><div class="stat" id="sf"></div></div>
</div>
<div id="lanes"></div>
<div style="display:flex;gap:14px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:10px">
<span><span style="display:inline-block;width:12px;height:12px;background:#F0997B;vertical-align:middle;border-radius:2px"></span> CPU geometry math</span>
<span><span style="display:inline-block;width:12px;height:12px;background:#993C1D;vertical-align:middle;border-radius:2px"></span> split, sew, validate topology</span>
<span><span style="display:inline-block;width:12px;height:12px;background:#7F77DD;vertical-align:middle;border-radius:2px"></span> tessellate</span>
<span><span style="display:inline-block;width:12px;height:12px;background:#D4537E;vertical-align:middle;border-radius:2px"></span> edit field graph, compile tape</span>
<span><span style="display:inline-block;width:12px;height:12px;background:#888780;vertical-align:middle;border-radius:2px"></span> copy CPU ↔ GPU</span>
<span><span style="display:inline-block;width:12px;height:12px;background:#1D9E75;vertical-align:middle;border-radius:2px"></span> GPU work</span>
<span>Illustrative model from i7-8700K and GTX 1080 peak specs, not measured. Shared time scale.</span>
</div>
<script>
const COL={int:'#F0997B',sew:'#993C1D',tes:'#7F77DD',tape:'#D4537E',cp:'#888780',gpu:'#1D9E75'};
const st={task:'make',n:12};
const fmt=us=>us<1000?(us<10?us.toFixed(1):Math.round(us))+' µs':us<1e6?(us/1000).toFixed(us<1e4?2:1)+' ms':(us/1e6).toFixed(2)+' s';
const GPU=8.9e12*0.4,PIX=2.07e6,STEPS=40;
function build(){const N=st.n,t=st.task,Fe=6+2*N,T=Fe*48+N*64;const B=[],F=[],holes=[];let tb=0,tf=0,tesDone=0;
 const renderF=PIX*STEPS*30*(1+Math.log2(N+1))/GPU*1e6, rasB=300+T*0.0004;
 if(t==='make'||t==='edit'){
```
<!-- context:end -->

## Connections
- [[Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs]] - `references` [INFERRED]
- [[Three timelines for drilling holes, tessellating and drawing all on CPU, the usual split, and the kernel pushed onto the GPU]] - `semantically_similar_to` [INFERRED]
- [[interactivesw08-brep-vs-field.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Explainer_Pages