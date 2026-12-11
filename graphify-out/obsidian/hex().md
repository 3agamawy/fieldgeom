---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L6"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# hex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:6](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:6)

```text
const hex = (s: string): Rgb => [0, 2, 4].map((i) => parseInt(s.slice(i, i + 2), 16) / 255) as Rgb;
```
<!-- context:end -->

## Connections
- [[look.ts]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107