---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 259"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# css()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:22](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:22)

```text
export const css = (c: Rgb) => `rgb(${c.map((x) => Math.round(255 * x)).join(',')})`;
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259