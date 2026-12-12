---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L474"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .show()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:474](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:474)

```text
  show(what: { solid: boolean; edges: boolean }) {
    this.shown = what;
    const on = what.solid && !this.map;
    if (this.solid) this.solid.visible = on && this.path === 'mesh';
    if (this.points) this.points.visible = on && this.path === 'witnesses';
    if (this.direct) this.direct.visible = on && this.path === 'direct';
    if (this.edges) this.edges.visible = what.edges;
    this.paint();
  }
```
<!-- context:end -->

## Connections
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[dot-setDirect()]] - `calls` [EXTRACTED]
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setPath()]] - `calls` [EXTRACTED]
- [[dot-setPoints()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98