---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# roundLine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:55)

```text
// One line for a round feature of an imported part: what it is and where.
export function roundLine(e: RoundEntry): string {
  const kind = KINDS[e.kind] ?? e.kind.split('_').join(' ');
  const size = e.radius_to !== e.radius && e.radius_to > 0
    ? `⌀${mm(2 * e.radius, 4)} to ⌀${mm(2 * e.radius_to, 4)}` : `⌀${mm(2 * e.radius, 4)}`;
  const long = Math.hypot(e.to[0] - e.from[0], e.to[1] - e.from[1], e.to[2] - e.from[2]);
  const depth = e.material ? `${mm(long, 4)} mm high` : e.through ? 'through' : `${mm(long, 4)} mm deep`;
  return `${kind} ${size}, ${depth}, at ${e.from.map((x) => mm(x, 3)).join(', ')}`;
}
```
<!-- context:end -->

## Connections
- [[Round()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74