---
source_file: "apps/web/src/timing.ts"
type: "code"
community: "Community 248"
location: "L5"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Times

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[timing.ts]] · [apps/web/src/timing.ts:5](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/timing.ts:5)

```text
// How long a file took to its outline, to the first picture of its solid while that is drawn, and
// to its solid, counted from the start of its own load.
// Each time is measured once: a tab that is shown again keeps what was measured then, and a file
// that this page did not open (one found after a reload) has no start and so no times.
export interface Times { outline?: number; picture?: number; solid?: number }
```
<!-- context:end -->

## Connections
- [[timing.ts]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248