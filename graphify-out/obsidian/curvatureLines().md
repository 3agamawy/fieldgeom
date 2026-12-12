---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 252"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# curvatureLines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:104](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:104)

```text
// ---------------------------------------------------------------------------- curvature
// The two radii under a click. A flat direction has no radius.
export function curvatureLines(c: Curvature): string[] {
  if (!c.found) return [`Not known: ${c.why}`];
  const one = (k: number | undefined, r: number | null | undefined) =>
    r === null || r === undefined || k === 0 ? 'flat' : `${mm(Math.abs(r), 6)} mm ${k! < 0 ? 'hollow' : 'bulging'}`;
  const how = c.by === 'closed form' ? 'from the formula of the face'
    : c.by === 'second derivatives' ? 'from the second derivatives of the face, at this point only'
    : `from ${c.evaluations} evaluations beside this point`;
  return [`Radii of curvature: ${one(c.k1, c.r1)} and ${one(c.k2, c.r2)}`, `${how}${c.status ? `, ${c.status.split('_').join(' ')}` : ''}`];
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[one()]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252