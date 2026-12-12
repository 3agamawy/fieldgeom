---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# isStale()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:36](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:36)

```text
// ---------------------------------------------------------------------------- stale results
// A result was made on a state of its model. Once the model has moved on, the result is of the
// model as it was: it stays on the screen, marked, until it is run again. An undo does not take
// the mark away: the state number never comes back.
export const isStale = (madeOn: number | undefined, state: number | undefined): boolean =>
```
<!-- context:end -->

## Connections
- [[ChecksPanel()]] - `calls` [EXTRACTED]
- [[DocumentPanel()]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74