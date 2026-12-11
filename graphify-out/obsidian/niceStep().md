---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# niceStep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:41](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:41)

```text
export function niceStep(x: number): number {  // 1, 2 or 5 times a power of ten, near x
  if (!(x > 0)) return 1;
  const p = 10 ** Math.floor(Math.log10(x));
  const m = x / p;
  return (m < 1.5 ? 1 : m < 3.5 ? 2 : m < 7.5 ? 5 : 10) * p;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `indirect_call` [INFERRED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107