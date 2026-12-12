---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# ModelState

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:13](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:13)

```text
// `change`: goes up with every edit, undo and redo of the model, and never comes back.
export interface ModelState extends Progress { id: number; name: string; bytes: number; change?: number }
```
<!-- context:end -->

## Connections
- [[Progress]] - `inherits` [EXTRACTED]
- [[app.tsx]] - `imports` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248