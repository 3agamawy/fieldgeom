---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L421"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setCamera()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:421](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:421)

```text
  setCamera(saved: Camera) {
    this.camera.position.fromArray(saved.position);
    this.controls.target.fromArray(saved.target);
    this.camera.up.fromArray(saved.up);
    Object.assign(this.camera, { zoom: saved.zoom, near: saved.near, far: saved.far });
    this.resize();
  }
```
<!-- context:end -->

## Connections
- [[dot-resize()_2]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98