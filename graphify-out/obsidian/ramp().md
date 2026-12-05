---
source_file: "docs/interactives/shim.js"
type: "code"
community: "Explainer Pages"
location: "L7"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# ramp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shim.js]] · [docs/interactives/shim.js:7](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/shim.js:7)

```javascript
function ramp(p,n,c,dk){var fill=dk?c[5]:c[0],st=dk?c[2]:c[4],th=dk?c[1]:c[5],ts=dk?c[2]:c[4];
 return p+'.c-'+n+'>rect,'+p+'.c-'+n+'>circle,'+p+'.c-'+n+'>ellipse,'+p+'rect.c-'+n+','+p+'circle.c-'+n+','+p+'ellipse.c-'+n+'{fill:'+fill+';stroke:'+st+'}'+p+'.c-'+n+'>text.t,'+p+'.c-'+n+'>text.th{fill:'+th+'}'+p+'.c-'+n+'>text.ts{fill:'+ts+'}';}
```
<!-- context:end -->

## Connections
- [[shim.js]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Explainer_Pages