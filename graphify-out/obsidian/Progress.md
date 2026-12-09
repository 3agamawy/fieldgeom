---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L5"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Progress

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:5](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:5)

```text
export interface Progress {
  state: 'queued' | 'running' | 'succeeded' | 'failed' | 'cancelled';
  stage: string;
  fraction: number;
  failure: string;
}
```
<!-- context:end -->

## Connections
- [[Drawing]] - `references` [EXTRACTED]
- [[JobStatus]] - `inherits` [EXTRACTED]
- [[ModelState]] - `inherits` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107