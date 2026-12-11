---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L361"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .mask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:361](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:361)

```text
  private mask(data: Float32Array) {
    const { places } = this.hidden;
    for (let i = 0; 4 * i < data.length; ++i) {
      const p = this.slicePatch[i]!;
      data[4 * i + 3] = places.has(p) ? -1 : p;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-setHidden()]] - `calls` [EXTRACTED]
- [[dot-setSlice()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98