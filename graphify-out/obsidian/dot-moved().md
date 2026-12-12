---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L340"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .moved()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:340](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:340)

```text
  private moved() {
    // A direct picture is of one view: after a move it is taken away until the next one comes.
    if (this.direct) this.setDirect(null);
    this.onMove();
  }
```
<!-- context:end -->

## Connections
- [[dot-constructor()]] - `calls` [EXTRACTED]
- [[dot-onMove()]] - `calls` [EXTRACTED]
- [[dot-resize()_2]] - `calls` [EXTRACTED]
- [[dot-setDirect()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98