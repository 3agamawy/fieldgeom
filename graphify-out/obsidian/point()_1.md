---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 252"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:64](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:64)

```text
export const point = (p: Vec, digits = 6) => p.map((x) => mm(Math.abs(x) < 5e-13 ? 0 : x, digits)).join(',  ');
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[faceLines()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252