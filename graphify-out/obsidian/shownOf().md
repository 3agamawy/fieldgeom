---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# shownOf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:113](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:113)

```text
const shownOf = (off: Off, group: string): Shown => (isOff(off, group) ? false : partlyOff(off, group) ? 'mixed' : true);
```
<!-- context:end -->

## Connections
- [[BranchTick()]] - `calls` [EXTRACTED]
- [[Places()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[isOff()]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[partlyOff()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107