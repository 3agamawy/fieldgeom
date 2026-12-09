---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .clear()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:91](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:91)

```text
  // ------------------------------------------------------------------------- what is drawn
  clear() {
    for (const x of [this.edges, this.solid, this.map, this.slice]) this.remove(x);
    this.edges = this.solid = this.map = this.slice = null;
    this.mark = null;
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-dispose()]] - `calls` [EXTRACTED]
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98