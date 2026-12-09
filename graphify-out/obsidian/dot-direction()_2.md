---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L357"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:357](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:357)

```text
  // The way the viewer looks, from the eye to the part.
  direction(): Vec { return this.camera.getWorldDirection(new THREE.Vector3()).toArray() as Vec; }
```
<!-- context:end -->

## Connections
- [[dot-click()]] - `calls` [EXTRACTED]
- [[Vec]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98