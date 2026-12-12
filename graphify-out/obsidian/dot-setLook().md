---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L390"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setLook()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:390](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:390)

```text
  setLook(look: { layer: Layer; outside: boolean; reach: number; step: number }) {
    this.sliceUniforms.layer.value = LAYERS.indexOf(look.layer);
    this.sliceUniforms.outside.value = look.outside;
    this.sliceUniforms.reach.value = look.reach;
    this.sliceUniforms.stride.value = look.step;
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98