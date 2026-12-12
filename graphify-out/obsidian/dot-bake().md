---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L323"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .bake()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:323](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:323)

```text
  // The colours of the direct picture, as the choice and the switches are now.
  private bake(): Uint8ClampedArray {
    const { r, camera } = this.directOf!;
    return directImage(r, camera, { byFace: this.byFace, picked: this.chosen.patches, hidden: this.hidden.faces });
  }
```
<!-- context:end -->

## Connections
- [[dot-rebake()]] - `calls` [EXTRACTED]
- [[dot-setDirect()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[directImage()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98