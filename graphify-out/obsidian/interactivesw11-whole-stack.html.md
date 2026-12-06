---
source_file: "docs/interactives/w11-whole-stack.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w11-whole-stack.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w11-whole-stack.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w11-whole-stack.html) · 90 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (90 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Fields through the whole stack</title><script src="shim.js"></script></head><body>
> <style>
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> .ctl{display:flex;gap:8px;flex-wrap:wrap;margin:6px 0 4px}
> .ctl button{font:inherit;font-size:13px;padding:5px 12px;border-radius:var(--radius);border:0.5px solid var(--border-strong);background:transparent;color:var(--text-primary);cursor:pointer}
> .ctl button:disabled{opacity:.45;cursor:default}
> #verdict{font-size:14px;color:var(--text-primary);margin:8px 0;min-height:22px;line-height:1.6}
> #verdict span{color:var(--text-secondary);font-size:13px}
> .row{display:flex;flex-wrap:wrap;gap:16px;padding:.25rem 0}
> .pane{flex:1 1 300px;border:0.5px solid var(--border);border-radius:12px;padding:12px;min-width:0}
> .pane h3{margin:0 0 2px;font-size:16px}
> .sub{font-size:13px;color:var(--text-secondary);margin:0 0 10px}
> .card{border:0.5px solid var(--border);border-radius:8px;padding:7px 10px;display:flex;align-items:center;gap:8px;transition:background .25s,border-color .25s}
> .card .nm{font-size:13px;color:var(--text-primary);flex:1}
> .card .nm span{display:block;font-size:12px;color:var(--text-muted)}
> .rep{font-size:11px;padding:2px 7px;border-radius:10px;white-space:nowrap}
> .dot{width:9px;height:9px;border-radius:50%;background:#1D9E75;flex:none;transition:background .25s}
> .card.stale{border-color:#EF9F27;background:var(--bg-warning)}
> .card.stale .dot{background:#EF9F27}
> .card.work .dot{background:#EF9F27;animation:pu .6s infinite alternate}
> .card.hit{border-color:#D85A30}
> @keyframes pu{to{opacity:.3}}
> .conv{font-size:12px;color:var(--text-secondary);padding:3px 0 3px 22px;position:relative}
> .conv:before{content:'';position:absolute;left:12px;top:0;bottom:0;border-left:1.5px solid var(--border-strong)}
> .conv b{font-weight:500;color:#993C1D}
> .hub{border:0.5px solid #1D9E75;background:var(--bg-success);border-radius:8px;padding:9px 10px;margin-bottom:6px;display:flex;align-items:center;gap:8px}
> .hub .nm{font-size:13px;color:var(--text-success);flex:1}
> .hub .nm span{display:block;font-size:12px;opacity:.8}
> .spokes{display:grid;grid-template-columns:1fr;gap:6px;padding-left:16px;border-left:1.5px solid #5DCAA5;margin-left:12px}
> .q{font-size:11px;color:var(--text-success)}
> .met{margin-top:12px;font-size:13px;color:var(--text-secondary);line-height:1.8;border-top:0.5px solid var(--border);padding-top:8px}
> .met b{font-weight:500;color:var(--text-primary)}
> .bar{height:8px;border-radius:4px;display:inline-block;vertical-align:middle;margin-right:6px}
> .log{font-size:12px;color:var(--text-secondary);min-height:36px;margin-top:6px;line-height:1.6}
> .log b{font-weight:500;color:var(--text-primary)}
> </style>
> <h2 class="sr-only">Interactive comparison of a translated CAD/CAM/inspection stack, where each stage holds its own converted copy of the geometry, against a field-native stack where every stage queries one field; buttons apply a design edit or trace a defect back to the design.</h2>
> <div class="ctl"><button id="bEdit">Edit: change the hole radius</button><button id="bTrace">Trace a defect back to the design</button><button id="bReset">Reset</button></div>
> <div id="verdict"></div>
> <div class="row">
> <div class="pane"><h3>Translated stack (today)</h3><p class="sub">Each stage holds its own converted copy</p><div id="L"></div><div class="log" id="logL"></div><div class="met" id="mL"></div></div>
> <div class="pane"><h3>Field throughout (fieldgeom)</h3><p class="sub">Every stage asks the same field</p><div id="R"></div><div class="log" id="logR"></div><div class="met" id="mR"></div></div>
> </div>
> <div style="font-size:12px;color:var(--text-secondary);margin-top:6px">Times and tolerances are typical example values, not measurements.</div>
> <script>
> const pill=(t,c)=>`<span class="rep" style="background:${c[0]};color:${c[1]}">${t}</span>`;
> const P={brep:['#EEEDFE','#3C3489'],mesh:['#FAECE7','#712B13'],cloud:['#F1EFE8','#444441'],field:['#E1F5EE','#085041']};
> const LS=[
>  {id:'d',nm:'Design',s:'CAD kernel',rep:'B-rep',c:P.brep},
>  {conv:'tessellate for display',err:0.01,t:2},
>  {id:'v',nm:'View',s:'renderer',rep:'triangles',c:P.mesh},
>  {conv:'export mesh to CAM',err:0.005,t:6},
>  {id:'m',nm:'Machine',s:'CAM toolpaths',rep:'CAM mesh',c:P.mesh},
>  {conv:'export STL for inspection',err:0.01,t:3},
>  {id:'i',nm:'Inspect',s:'scan vs nominal',rep:'mesh + point cloud',c:P.cloud}];
> const RS=[{id:'v',nm:'View',s:'ray-march + brick cache',q:'renders f = 0'},{id:'m',nm:'Machine',s:'toolpaths, engagement',q:'offsets f by tool radius'},{id:'i',nm:'Inspect',s:'scan vs nominal',q:'evaluates f at scan points'}];
> function card(o,side){return `<div class="card" id="${side}${o.id}"><span class="dot"></span><div class="nm">${o.nm}<span>${o.s}</span></div>${o.q?`<span class="q">${o.q}</span>`:pill(o.rep,o.c)}</div>`;}
> function build(){
>  document.getElementById('L').innerHTML=LS.map(o=>o.conv?`<div class="conv">↓ ${o.conv} · <b>±${o.err} mm</b>, ids lost</div>`:card(o,'L')).join('');
>  document.getElementById('R').innerHTML=`<div class="hub" id="Rd"><span class="dot"></span><div class="nm">Design: the field graph<span>one source · face ids · error bound</span></div>${pill('field',P.field)}</div><div class="spokes">${RS.map(o=>card(o,'R')).join('')}</div>`;
>  metrics();}
> const errL=0.001+LS.filter(o=>o.conv).reduce((a,o)=>a+o.err,0),errR=0.002;
> function metrics(){const w=v=>Math.max(4,v/errL*180);
>  document.getElementById('mL').innerHTML=`<b>4</b> copies of the geometry · <b>3</b> translations<br>Error stack <span class="bar" style="width:${w(errL)}px;background:#D85A30"></span><b>±${errL.toFixed(3)} mm</b>, unbounded in places<br>Face identity: <b>lost at the first export</b>`;
>  document.getElementById('mR').innerHTML=`<b>1</b> copy of the geometry · <b>0</b> translations after import<br>Error stack <span class="bar" style="width:${w(errR)}px;background:#1D9E75"></span><b>±${errR.toFixed(3)} mm</b>, certified on every answer<br>Face identity: <b>kept on every result</b>`;}
> const sleep=ms=>new Promise(r=>setTimeout(r,ms));
> const $=id=>document.getElementById(id);
> let busy=false;
> function lock(v){busy=v;['bEdit','bTrace','bReset'].forEach(b=>$(b).disabled=v);}
> async function edit(){if(busy)return;lock(true);build();$('verdict').innerHTML='';
>  $('logL').innerHTML='<b>Hole radius 4.5 → 5 mm</b> in the CAD model.';$('logR').innerHTML='<b>Hole radius 4.5 → 5 mm</b>: one number in the graph.';
>  $('Ld').classList.add('work');$('Rd').classList.add('work');await sleep(500);$('Ld').classList.remove('work');$('Rd').classList.remove('work');
>  ['v','m','i'].forEach(k=>$('L'+k).classList.add('stale'));
>  $('logR').innerHTML='<b>Done.</b> View, machining and inspection already see the new hole: they ask the field, so nothing is stale. Toolpaths re-run their queries, nothing is converted.';
>  let tot=0;const steps=LS.filter(o=>o.conv);const ids=['v','m','i'];
>  for(let k=0;k<3;k++){const el=$('L'+ids[k]);el.classList.remove('stale');el.classList.add('work');tot+=steps[k].t;
>   $('logL').innerHTML=`Re-running <b>${steps[k].conv}</b>… (${tot} s so far)`;await sleep(900);el.classList.remove('work');}
>  $('logL').innerHTML=`<b>Done after ${tot} s of conversions</b>, plus re-checking that every copy still matches. Miss one and a stage works on the old hole.`;
>  $('verdict').innerHTML=`An edit flows through 3 converters on the left and 0 on the right.<br><span>On the left every downstream copy went stale and had to be regenerated. On the right there is only one copy to change.</span>`;lock(false);}
> async function trace(){if(busy)return;lock(true);build();$('verdict').innerHTML='';
>  $('Li').classList.add('hit');$('Ri').classList.add('hit');
>  $('logL').innerHTML='Scan point is <b>+0.04 mm</b> off nominal…';$('logR').innerHTML='Scan point is <b>+0.04 mm</b> off nominal…';await sleep(700);
>  $('logL').innerHTML='Nearest nominal is <b>triangle #48,213</b> of the inspection STL…';
>  $('logR').innerHTML=`Probe returns <b>d = +0.040 ± 0.002 mm, face F5</b> (cylinder of the hole, STEP entity #1234, instance 1).`;$('Rd').classList.add('hit');await sleep(900);
>  $('logL').innerHTML='Triangle #48,213 has no link to a CAD face. Someone opens the CAD model and <b>matches it by eye</b>. And ±0.04 is close to the ±0.026 mm conversion error, so is it a real defect?';$('Ld').classList.add('stale');
>  $('verdict').innerHTML=`The defect points straight to face F5 on the right.<br><span>On the left the trail ends at a triangle, and the measurement is muddied by the copies' own error. On the right the answer names the design face and carries its own error bound.</span>`;lock(false);}
> $('bEdit').onclick=edit;$('bTrace').onclick=trace;$('bReset').onclick=()=>{if(!busy){build();$('logL').innerHTML='';$('logR').innerHTML='';$('verdict').innerHTML='';}};
> build();
> </script>
> </body></html>
> ```
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `references` [EXTRACTED]
- [[An edit passes three converters on the translated side and none on the field side]] - `references` [EXTRACTED]
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Field throughout view, machining and inspection all query the one field graph, which keeps face ids and the error bound]] - `references` [EXTRACTED]
- [[Part three fields through the whole stack (w11)]] - `references` [EXTRACTED]
- [[Translated stack design B-rep, display triangles, CAM mesh, inspection mesh; three conversions, ids lost, errors add up]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[imgwhole-stack.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages