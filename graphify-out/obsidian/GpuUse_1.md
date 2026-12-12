---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 248"
location: "L6"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# GpuUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.ts]] · [apps/web/src/gpu.ts:6](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts:6)

```text
// What the graphics card did for a drawing or a cut, as the service says it (`gpu_json` in
// apps/service/service.cpp, api::GpuUse): whether it was used, why not, how many points it was
// asked about and how many of those it left to the processor.
// `needed`: left to the processor because its bricks did not fit in the memory left, the bytes
// they would need at least.
export interface GpuUse { used: boolean; why: string; points: number; left: number; needed?: number }
```
<!-- context:end -->

## Connections
- [[gpu.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248