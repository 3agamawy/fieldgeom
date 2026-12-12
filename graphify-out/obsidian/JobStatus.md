---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# JobStatus

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:16](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:16)

```text
// `pictures`: of a drawing, how many it has shown so far while it goes on. `made_on`: the state of
// its model the job was started on. `stale`: the model has moved on since.
export interface JobStatus extends Progress {
  id: number; model: number; kind: string; pictures?: number; made_on?: number; stale?: boolean;
}
```
<!-- context:end -->

## Connections
- [[Progress]] - `inherits` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248