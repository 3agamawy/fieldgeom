---
source_file: "apps/web/test/gpu.test.ts"
type: "code"
community: "Community 248"
location: "L6"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# shares()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu.test.ts]] · [apps/web/test/gpu.test.ts:6](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/gpu.test.ts:6)

```text
const shares = (line: string) => /^GPU: ([0-9.]+)% of the points, processor: ([0-9.]+)%$/.exec(line)!.slice(1).map(Number);
```
<!-- context:end -->

## Connections
- [[gpu.test.ts]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248