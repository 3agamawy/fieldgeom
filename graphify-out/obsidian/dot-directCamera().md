---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L334"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .directCamera()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:334](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:334)

```text
  // The camera the engine needs for a picture of what the screen shows, `rows` pixels high.
  directCamera(rows: number): DirectCamera {
    const c = this.camera;
    return directCamera(this.getCamera(), (c.top - c.bottom) / c.zoom, (c.right - c.left) / (c.top - c.bottom), rows);
  }
```
<!-- context:end -->

## Connections
- [[dot-directCamera()]] - `calls` [EXTRACTED]
- [[dot-getCamera()]] - `calls` [EXTRACTED]
- [[DirectCamera]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98