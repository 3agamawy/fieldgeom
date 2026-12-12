---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 240"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# gpuLine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.ts]] · [apps/web/src/gpu.ts:18](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts:18)

```text
// One line for the page. The two shares add up to 100% as shown, and a share that is not nothing
// never shows as 0 or as 100: then more decimals are shown.
export function gpuLine(gpu: GpuUse | undefined): string {
  if (!gpu) return '';
  if (!gpu.used && gpu.needed) {
    return `Processor only: not enough memory for its bricks, they would need at least ${megabytes(gpu.needed)}`;
  }
  if (!gpu.used || gpu.points === 0 || gpu.left >= gpu.points) {
    const why = gpu.why || (!gpu.used ? 'the service gave no reason'
      : gpu.points === 0 ? 'the graphics card was asked about no point' : 'the graphics card left every point to it');
    return `Processor only: ${why}`;
  }
  if (gpu.left === 0) return 'GPU: 100% of the points, processor: 0%';
  const share = (100 * (gpu.points - gpu.left)) / gpu.points;
  let digits = 1;
  while (digits < 9 && (Number(share.toFixed(digits)) >= 100 || Number(share.toFixed(digits)) <= 0)) ++digits;
  const card = share.toFixed(digits);
  return `GPU: ${card}% of the points, processor: ${(100 - Number(card)).toFixed(digits)}%`;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[gpu.test.ts]] - `imports` [EXTRACTED]
- [[gpu.ts]] - `contains` [EXTRACTED]
- [[megabytes()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240