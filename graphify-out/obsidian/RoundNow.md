---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# RoundNow

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:124](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:124)

```text
export interface RoundNow {
  state: 'ok' | 'changed' | 'ambiguous' | 'broken'; reason: string; edited: boolean; removed: boolean;
  radius: number; shift: Vec; touched: string[];
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248