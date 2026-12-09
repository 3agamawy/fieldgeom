---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 248"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# memoryLine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.ts]] · [apps/web/src/gpu.ts:37](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts:37)

```text
// "memory: used of allowed", for the header.
export function memoryLine(m: MemoryUse | undefined): string {
  if (!m) return '';
  if (m.allowed === 0) return `memory: none for the GPU (${m.from})`;
  return `memory: ${megabytes(m.used)} used of ${megabytes(m.allowed)} allowed`;
}
```
<!-- context:end -->

## Connections
- [[App()]] - `calls` [EXTRACTED]
- [[app.tsx]] - `imports` [EXTRACTED]
- [[gpu.test.ts]] - `imports` [EXTRACTED]
- [[gpu.ts]] - `contains` [EXTRACTED]
- [[megabytes()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248