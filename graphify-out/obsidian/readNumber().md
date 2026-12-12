---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# readNumber()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:42](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:42)

```text
// ---------------------------------------------------------------------------- typed numbers
// One number typed by a person, or null.
export function readNumber(text: string): number | null {
  const t = text.trim().replace(',', '.');
  if (t === '') return null;
  const n = Number(t);
  return Number.isFinite(n) ? n : null;
}
```
<!-- context:end -->

## Connections
- [[Size()_1]] - `calls` [EXTRACTED]
- [[ask()_7]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]
- [[editOf()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74