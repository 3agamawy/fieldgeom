---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L492"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# say()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:492](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:492)

```text
  const say = (s: Omit<Spot, 'from'>) => {
    setSpot((before) => ({ ...s, on: state, from: before?.sample.point }));
    port.current?.setMark(s.sample.point);
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[click()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252