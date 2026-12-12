---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:124](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:124)

```text
  private add<T extends THREE.Object3D>(x: T): T {
    x.frustumCulled = false;
    this.scene.add(x);
    return x;
  }
```
<!-- context:end -->

## Connections
- [[dot-setDirect()]] - `calls` [EXTRACTED]
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setOutline()]] - `calls` [EXTRACTED]
- [[dot-setPoints()]] - `calls` [EXTRACTED]
- [[dot-setSlice()]] - `calls` [EXTRACTED]
- [[dot-setSolid()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98