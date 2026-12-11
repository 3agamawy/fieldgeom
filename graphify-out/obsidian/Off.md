---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Off

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:171](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:171)

```text
// ------------------------------------------------------------------------- what is switched off
// A group is a place of a part ("3", by its number) or a shape of a design ("n5", by its node).
// Its members are its faces: of a part by their number in it, of a shape by the patch. Off holds
// "3" when all of it is off, and "3/12" when that face is.
export type Off = ReadonlySet<string>;
```
<!-- context:end -->

## Connections
- [[Kept_2]] - `references` [EXTRACTED]
- [[Switches]] - `references` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107