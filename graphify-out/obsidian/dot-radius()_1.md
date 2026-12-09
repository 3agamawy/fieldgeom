---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L339"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .radius()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:339](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:339)

```text
  // ------------------------------------------------------------------------- looking
  private radius() {
    const [lo, hi] = this.box;
    return 0.5 * Math.hypot(hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]) || 1;
  }
```
<!-- context:end -->

## Connections
- [[dot-look()_3]] - `calls` [EXTRACTED]
- [[dot-resize()_2]] - `calls` [EXTRACTED]
- [[dot-setCut()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98