---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L327"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .rebake()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:327](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:327)

```text
  private rebake() {
    const texture = this.direct?.material.uniforms.image?.value as THREE.DataTexture | undefined;
    if (!texture || !this.directOf) return;
    (texture.image.data as Uint8ClampedArray).set(this.bake());
    texture.needsUpdate = true;
  }
```
<!-- context:end -->

## Connections
- [[dot-bake()]] - `calls` [EXTRACTED]
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[dot-trim()_1]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98