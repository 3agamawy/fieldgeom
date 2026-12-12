---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# editOf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:79](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:79)

```text
// The edit a person asked for, or the reason it cannot be asked.
export function editOf(e: RoundEntry, op: RoundEdit['op'], typed: string): RoundEdit | string {
  if (!editable(e)) return `It is ${e.state}: ${e.reason}`;
  const at = { solid: e.solid, index: e.index };
  if (op === 'remove') return { ...at, op };
  if (op === 'resize') {
    const d = readNumber(typed);
    if (d === null || !(d > 0)) return 'Type the new diameter in mm, above 0.';
    return { ...at, op, radius: d / 2 };
  }
  const parts = typed.trim().split(/[\s,;]+/).filter((p) => p !== '').map((p) => readNumber(p));
  if (parts.length !== 3 || parts.some((p) => p === null)) return 'Type how far to move it: x y z, in mm.';
  if (parts.every((p) => p === 0)) return 'That moves it nowhere.';
  return { ...at, op, by: parts as Vec };
}
```
<!-- context:end -->

## Connections
- [[Round()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]
- [[editable()]] - `calls` [EXTRACTED]
- [[readNumber()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74