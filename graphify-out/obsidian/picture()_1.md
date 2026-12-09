---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:56](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:56)

```text
  // A picture that cannot be had is not needed: the solid follows.
  const picture = (id: number) => api.picture(id).then((r) => {
    if (d.done === undefined && !stop.signal.aborted) { d.picture = r; d.show?.(r); }
  }, () => undefined);
```
<!-- context:end -->

## Connections
- [[drawingOf()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252