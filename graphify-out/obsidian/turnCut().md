---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 259"
location: "L226"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# turnCut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:226](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:226)

```text
  const turnCut = (a: number | null) => {
    // Take away the half that faces the viewer.
    if (a !== null && port.current) setFlip(port.current.direction()[a]! < 0 ? -1 : 1);
    setAxis(a);
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259