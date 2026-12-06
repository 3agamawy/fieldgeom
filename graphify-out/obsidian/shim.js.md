---
source_file: "docs/interactives/shim.js"
type: "code"
community: "Explainer Pages"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# shim.js

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/shim.js](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/shim.js) · 19 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (19 lines)
> ```javascript
> (function(){
> try{if(window.parent!==window){var t=window.parent.document.documentElement.dataset.theme;if(t)document.documentElement.dataset.mode=t;}}catch(e){}
> var R={purple:['#EEEDFE','#CECBF6','#AFA9EC','#7F77DD','#534AB7','#3C3489','#26215C'],teal:['#E1F5EE','#9FE1CB','#5DCAA5','#1D9E75','#0F6E56','#085041','#04342C'],coral:['#FAECE7','#F5C4B3','#F0997B','#D85A30','#993C1D','#712B13','#4A1B0C'],pink:['#FBEAF0','#F4C0D1','#ED93B1','#D4537E','#993556','#72243E','#4B1528'],gray:['#F1EFE8','#D3D1C7','#B4B2A9','#888780','#5F5E5A','#444441','#2C2C2A'],blue: …
> var L='--surface-0:#f1efe8;--surface-1:#faf9f5;--surface-2:#ffffff;--bg-neutral:rgba(0,0,0,.05);--bg-accent:#e6f1fb;--bg-warning:#faeeda;--bg-success:#e1f5ee;--bg-danger:#fcebeb;--text-primary:#1f1e1d;--text-secondary:#5f5e5a;--text-muted:#888780;--text-accent:#185fa5;--text-warning:#854f0b;--text-success:#0f6e56;--text-danger:#a32d2d;--border:rgba(0,0,0,.12);--border-strong:rgba(0,0,0,.24);--bord …
> var D='--surface-0:#161615;--surface-1:#222220;--surface-2:#2c2c2a;--bg-neutral:rgba(255,255,255,.06);--bg-accent:#0c447c;--bg-warning:#633806;--bg-success:#085041;--bg-danger:#791f1f;--text-primary:#f1efe8;--text-secondary:#c2c0b6;--text-muted:#9c9a92;--text-accent:#85b7eb;--text-warning:#fac775;--text-success:#9fe1cb;--text-danger:#f09595;--border:rgba(255,255,255,.12);--border-strong:rgba(255,2 …
> var C='--radius:8px;--font-sans:"Overpass",system-ui,-apple-system,"Segoe UI",sans-serif;--font-mono:ui-monospace,Consolas,monospace;--font-voice:Georgia,serif;--p:var(--text-primary);--s:var(--text-secondary);--t:var(--text-muted);--bg2:var(--surface-1);--b:var(--border);';
> function ramp(p,n,c,dk){var fill=dk?c[5]:c[0],st=dk?c[2]:c[4],th=dk?c[1]:c[5],ts=dk?c[2]:c[4];
>  return p+'.c-'+n+'>rect,'+p+'.c-'+n+'>circle,'+p+'.c-'+n+'>ellipse,'+p+'rect.c-'+n+','+p+'circle.c-'+n+','+p+'ellipse.c-'+n+'{fill:'+fill+';stroke:'+st+'}'+p+'.c-'+n+'>text.t,'+p+'.c-'+n+'>text.th{fill:'+th+'}'+p+'.c-'+n+'>text.ts{fill:'+ts+'}';}
> var rl='',rd1='',rd2='';for(var k in R){rl+=ramp('',k,R[k],0);rd1+=ramp(':root[data-mode=dark] ',k,R[k],1);rd2+=ramp(':root:not([data-mode]) ',k,R[k],1);}
> var css=':root{'+C+L+'color-scheme:light}:root[data-mode=dark]{'+D+'color-scheme:dark}@media (prefers-color-scheme:dark){:root:not([data-mode]){'+D+'color-scheme:dark}'+rd2+'}'+rd1+
> 'html,body{background:transparent}body{margin:0;padding:4px 2px 8px;font:16px/1.7 var(--font-sans);color:var(--text-primary)}h1,h2,h3{font-weight:500;color:var(--text-primary)}h3{font-size:16px}'+
> 'svg text.t{font:400 14px var(--font-sans);fill:var(--text-primary)}svg text.ts{font:400 12px var(--font-sans);fill:var(--text-secondary)}svg text.th{font:500 14px var(--font-sans);fill:var(--text-primary)}'+
> '.box{fill:var(--surface-1);stroke:var(--border-strong)}.node{cursor:default}.arr{stroke:var(--text-muted);stroke-width:1.5;fill:none}.leader{stroke:var(--text-muted);stroke-width:.5;stroke-dasharray:3 3;fill:none}'+rl;
> var s=document.createElement('style');s.textContent=css;document.head.appendChild(s);
> window.sendPrompt=function(){};window.openLink=function(u){window.open(u,'_blank');};
> function post(){try{window.parent.postMessage({fgH:Math.ceil(document.body.getBoundingClientRect().height)+16},'*');}catch(e){}}
> document.addEventListener('DOMContentLoaded',function(){var ro=new ResizeObserver(post);ro.observe(document.body);post();});
> window.addEventListener('load',post);
> })();
> ```
<!-- context:end -->

## Connections
- [[Each page sits in an iframe whose height follows a message (fgH) posted through shim.js]] - `references` [INFERRED]
- [[interactivesw01-stack.html]] - `references` [EXTRACTED]
- [[interactivesw02-plate-2d.html]] - `references` [EXTRACTED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]
- [[interactivesw04-bvh.html]] - `references` [EXTRACTED]
- [[interactivesw05-plate-3d.html]] - `references` [EXTRACTED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]
- [[interactivesw07-brep-pipeline.html]] - `references` [EXTRACTED]
- [[interactivesw08-brep-vs-field.html]] - `references` [EXTRACTED]
- [[interactivesw09-gpu-generations.html]] - `references` [EXTRACTED]
- [[interactivesw10-two-chip-race.html]] - `references` [EXTRACTED]
- [[interactivesw11-whole-stack.html]] - `references` [EXTRACTED]
- [[post()]] - `indirect_call` [INFERRED]
- [[ramp()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Explainer_Pages