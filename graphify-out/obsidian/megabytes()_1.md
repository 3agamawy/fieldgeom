---
source_file: "apps/web/src/gpu.ts"
type: "code"
community: "Community 248"
location: "L11"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# megabytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.ts]] · [apps/web/src/gpu.ts:11](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/gpu.ts:11)

```text
function megabytes(bytes: number): string {
  const mb = bytes / 2 ** 20;
  return `${mb.toFixed(mb < 10 ? 1 : 0)} MB`;
}
```
<!-- context:end -->

## Connections
- [[gpu.ts]] - `contains` [EXTRACTED]
- [[gpuLine()]] - `calls` [EXTRACTED]
- [[memoryLine()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248