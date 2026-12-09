---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 259"
location: "L276"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# say()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:276](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:276)

```text
  const say = (s: Omit<Spot, 'from'>) => {
    setSpot((before) => ({ ...s, from: before?.sample.point }));
    port.current?.setMark(s.sample.point);
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[click()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259