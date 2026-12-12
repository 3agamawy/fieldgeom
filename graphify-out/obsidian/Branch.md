---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Branch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:172](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:172)

```text
// The places of the parts as a tree. The file gives each place a path: "frame / bolt".
export interface Branch { name: string; branches: Branch[]; places: { instance: number; name: string }[] }
```
<!-- context:end -->

## Connections
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107