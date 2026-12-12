---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .dispose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:100](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:100)

```text
  dispose() {
    this.watcher.disconnect();
    this.controls.dispose();
    this.clear();
    this.renderer.dispose();
    this.renderer.forceContextLoss();  // a browser allows only a few at a time
  }
```
<!-- context:end -->

## Connections
- [[dot-clear()_1]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98