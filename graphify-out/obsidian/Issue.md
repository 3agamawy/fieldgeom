---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 252"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Issue

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:15](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:15)

```text
export interface Issue {
  severity: 'info' | 'warning' | 'error' | 'fatal';
  code: string;
  id?: number;
  message: string;
  effect: string;
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252