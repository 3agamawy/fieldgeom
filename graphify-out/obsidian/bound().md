---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 252"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# bound()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:55)

```text
// An error bound, with two digits. Never rounded down.
export function bound(v: number | null | undefined): string {
  if (v === null || v === undefined || !Number.isFinite(v)) return 'none';
  if (v <= 0) return '0 mm';
  const p = 10 ** (Math.floor(Math.log10(v)) - 1);
  let up = Math.ceil(v / p) * p;
  while (Number(up.toPrecision(2)) < v) up += 0.5 * p;
  const n = Number(up.toPrecision(2));
  return (n < 1e-4 ? n.toExponential(1) : String(n)) + ' mm';
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[dfmLines()]] - `calls` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[readOutLines()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252