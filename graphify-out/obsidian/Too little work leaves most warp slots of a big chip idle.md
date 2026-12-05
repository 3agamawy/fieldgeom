---
source_file: "docs/interactives/w10-two-chip-race.html"
type: "concept"
community: "Explainer Pages"
location: "L84"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Too little work leaves most warp slots of a big chip idle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw10-two-chip-race.html|docs/interactives/w10-two-chip-race.html]] · [docs/interactives/w10-two-chip-race.html:84](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w10-two-chip-race.html:84)

```html
 else{s+=`Launch and copy ${fmt(X.ovh)}. ${X.tiles} warps of work for ${X.slots} warp slots${X.tiles<X.slots?`: ${Math.round((1-X.tiles/X.slots)*100)}% of the chip sits idle`:''}. ${Math.round(X.eff*100)}% of lane work is useful.`;}
```
<!-- context:end -->

## Connections
- [[GPU launch and copy overhead decides small jobs]] - `conceptually_related_to` [INFERRED]
- [[imgtwo-chip-race.png]] - `references` [EXTRACTED]
- [[interactivesw10-two-chip-race.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages