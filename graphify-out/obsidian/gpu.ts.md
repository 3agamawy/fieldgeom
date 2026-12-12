---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 240"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# gpu.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/gpu.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts) · 41 lines

Recent commits:

- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `f310b7de0` · Say on the page what the GPU did, and why not

Opening comment:

```text
// What the graphics card did for a drawing or a cut, as the service says it (`gpu_json` in
// apps/service/service.cpp, api::GpuUse): whether it was used, why not, how many points it was
// asked about and how many of those it left to the processor.
// `needed`: left to the processor because its bricks did not fit in the memory left, the bytes
// they would need at least.
```

> [!abstract]- Full source (41 lines)
> ```text
> // What the graphics card did for a drawing or a cut, as the service says it (`gpu_json` in
> // apps/service/service.cpp, api::GpuUse): whether it was used, why not, how many points it was
> // asked about and how many of those it left to the processor.
> // `needed`: left to the processor because its bricks did not fit in the memory left, the bytes
> // they would need at least.
> export interface GpuUse { used: boolean; why: string; points: number; left: number; needed?: number }
>
> // The memory the bricks of all open files may take, and what they take (`memory` in the state).
> export interface MemoryUse { used: number; allowed: number; from: string }
>
> function megabytes(bytes: number): string {
>   const mb = bytes / 2 ** 20;
>   return `${mb.toFixed(mb < 10 ? 1 : 0)} MB`;
> }
>
> // One line for the page. The two shares add up to 100% as shown, and a share that is not nothing
> // never shows as 0 or as 100: then more decimals are shown.
> export function gpuLine(gpu: GpuUse | undefined): string {
>   if (!gpu) return '';
>   if (!gpu.used && gpu.needed) {
>     return `Processor only: not enough memory for its bricks, they would need at least ${megabytes(gpu.needed)}`;
>   }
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
>
> // "memory: used of allowed", for the header.
> export function memoryLine(m: MemoryUse | undefined): string {
>   if (!m) return '';
>   if (m.allowed === 0) return `memory: none for the GPU (${m.from})`;
>   return `memory: ${megabytes(m.used)} used of ${megabytes(m.allowed)} allowed`;
> }
> ```
<!-- context:end -->

## Connections
- [[GpuUse_1]] - `contains` [EXTRACTED]
- [[MemoryUse_1]] - `contains` [EXTRACTED]
- [[app.tsx]] - `imports_from` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[gpu.test.ts]] - `imports_from` [EXTRACTED]
- [[gpuLine()]] - `contains` [EXTRACTED]
- [[megabytes()_1]] - `contains` [EXTRACTED]
- [[memoryLine()]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240