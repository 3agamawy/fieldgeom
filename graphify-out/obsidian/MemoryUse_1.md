---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 240"
location: "L9"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# MemoryUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.ts]] · [apps/web/src/gpu.ts:9](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts:9)

```text
// The memory the bricks of all open files may take, and what they take (`memory` in the state).
export interface MemoryUse { used: number; allowed: number; from: string }
```
<!-- context:end -->

## Connections
- [[State_5]] - `references` [EXTRACTED]
- [[app.tsx]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports` [EXTRACTED]
- [[gpu.ts]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240