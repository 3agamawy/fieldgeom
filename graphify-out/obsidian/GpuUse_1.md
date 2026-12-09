---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 277"
location: "L4"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# GpuUse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.ts]] · [apps/web/src/gpu.ts:4](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts:4)

```text
// What the graphics card did for a drawing or a cut, as the service says it (`gpu_json` in
// apps/service/service.cpp, api::GpuUse): whether it was used, why not, how many points it was
// asked about and how many of those it left to the processor.
export interface GpuUse { used: boolean; why: string; points: number; left: number }
```
<!-- context:end -->

## Connections
- [[gpu.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277