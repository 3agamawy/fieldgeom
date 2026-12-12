---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L6"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Progress

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:6](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:6)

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
- [[document.tsx]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248