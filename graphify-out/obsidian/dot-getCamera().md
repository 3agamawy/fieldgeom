---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L359"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .getCamera()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:359](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:359)

```text
  // Where the camera is, to come back to it.
  getCamera(): Camera {
    const c = this.camera;
    return { position: c.position.toArray(), target: this.controls.target.toArray(), up: c.up.toArray(), zoom: c.zoom, near: c.near, far: c.far };
  }
```
<!-- context:end -->

## Connections
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98