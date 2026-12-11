---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L323"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setHidden()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:323](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:323)

```text
  // Faces that are hidden are left out of the triangles and the edges, and parts out of the cut.
  setHidden(hidden: Hidden) {
    this.hidden = hidden;
    this.trim();
    const texture = this.slice?.material.uniforms.data?.value as THREE.DataTexture | undefined;
    if (texture) {
      this.mask(texture.image.data as Float32Array);
      texture.needsUpdate = true;
    }
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-mask()]] - `calls` [EXTRACTED]
- [[dot-trim()_1]] - `calls` [EXTRACTED]
- [[Hidden]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98