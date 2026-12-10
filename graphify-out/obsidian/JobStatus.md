---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L14"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# JobStatus

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:14](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:14)

```text
// `pictures`: of a drawing, how many it has shown so far while it goes on.
export interface JobStatus extends Progress { id: number; model: number; kind: string; pictures?: number }
```
<!-- context:end -->

## Connections
- [[Progress]] - `inherits` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107