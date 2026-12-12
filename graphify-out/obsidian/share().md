---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# share()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:139](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:139)

```text
// A share as a percentage. One that is not nothing never shows as 0%, and one that is not all
// never as 100%.
export function share(part: number, whole: number): string {
  if (whole <= 0) return 'none';
  if (part <= 0) return '0%';
  if (part >= whole) return '100%';
  const p = (100 * part) / whole;
  let digits = 0;
  while (digits < 6 && (Number(p.toFixed(digits)) >= 100 || Number(p.toFixed(digits)) <= 0)) ++digits;
  return p.toFixed(digits) + '%';
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[dfmLines()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[readOutLines()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74