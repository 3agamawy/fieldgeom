---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L218"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setCut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:218](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:218)

```text
  // The cut itself, and the field on it.
  setCut(cut: Cut | null) {
    const u = this.cutUniforms;
    u.cutting.value = cut !== null;
    if (cut) {
      u.cutNormal.value.set(...cut.normal);
      u.cutAt.value = u.cutNormal.value.dot(new THREE.Vector3(...cut.point)) - 1e-5 * this.radius();
    } else {
      this.remove(this.slice);
      this.slice = null;
    }
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-radius()_1]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98