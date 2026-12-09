---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 277"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# gpu.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/gpu.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts) · 21 lines

Recent commits:

- 2026-12-09 · `03a66193a` · Say on the page what the GPU did, and why not

Opening comment:

```text
// What the graphics card did for a drawing or a cut, as the service says it (`gpu_json` in
// apps/service/service.cpp, api::GpuUse): whether it was used, why not, how many points it was
// asked about and how many of those it left to the processor.
```

> [!abstract]- Full source (21 lines)
> ```text
> // What the graphics card did for a drawing or a cut, as the service says it (`gpu_json` in
> // apps/service/service.cpp, api::GpuUse): whether it was used, why not, how many points it was
> // asked about and how many of those it left to the processor.
> export interface GpuUse { used: boolean; why: string; points: number; left: number }
>
> // One line for the page. The two shares add up to 100% as shown, and a share that is not nothing
> // never shows as 0 or as 100: then more decimals are shown.
> export function gpuLine(gpu: GpuUse | undefined): string {
>   if (!gpu) return '';
>   if (!gpu.used || gpu.points === 0 || gpu.left >= gpu.points) {
>     const why = gpu.why || (!gpu.used ? 'the service gave no reason'
>       : gpu.points === 0 ? 'the graphics card was asked about no point' : 'the graphics card left every point to it');
>     return `Processor only: ${why}`;
>   }
>   if (gpu.left === 0) return 'GPU: 100% of the points, processor: 0%';
>   const share = (100 * (gpu.points - gpu.left)) / gpu.points;
>   let digits = 1;
>   while (digits < 9 && (Number(share.toFixed(digits)) >= 100 || Number(share.toFixed(digits)) <= 0)) ++digits;
>   const card = share.toFixed(digits);
>   return `GPU: ${card}% of the points, processor: ${(100 - Number(card)).toFixed(digits)}%`;
> }
> ```
<!-- context:end -->

## Connections
- [[GpuUse_1]] - `contains` [EXTRACTED]
- [[gpu.test.ts]] - `imports_from` [EXTRACTED]
- [[gpuLine()]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277