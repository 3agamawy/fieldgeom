---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L345"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:345](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:345)

```text
  look(from: Vec | null) {  // null: the same way, everything in the picture
    const centre = new THREE.Vector3(...this.box[0]).add(new THREE.Vector3(...this.box[1])).multiplyScalar(0.5);
    const way = from ? new THREE.Vector3(...from) : this.camera.position.clone().sub(this.controls.target);
    const r = this.radius();
    this.controls.target.copy(centre);
    this.camera.position.copy(centre).addScaledVector(way.normalize(), 10 * r);
    this.camera.near = 0.1 * r;
    this.camera.far = 20 * r;
    this.camera.zoom = 1;
    this.resize();
  }
```
<!-- context:end -->

## Connections
- [[dot-radius()_1]] - `calls` [EXTRACTED]
- [[dot-resize()_2]] - `calls` [EXTRACTED]
- [[dot-setBox()]] - `calls` [EXTRACTED]
- [[Vec]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98