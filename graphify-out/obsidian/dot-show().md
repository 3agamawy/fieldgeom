---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L302"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .show()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:302](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:302)

```text
  show(what: { solid: boolean; edges: boolean }) {
    this.shown = what;
    if (this.solid) this.solid.visible = what.solid && !this.map;
    if (this.edges) this.edges.visible = what.edges;
    this.paint();
  }
```
<!-- context:end -->

## Connections
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98