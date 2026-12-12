---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L282"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# seconds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:282](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:282)

```text
// One line about a direct picture or about the points, from what the service says of it.
const seconds = (s: number) => `${s < 10 ? s.toFixed(s < 0.1 ? 3 : 2) : s.toFixed(0)} s`;
```
<!-- context:end -->

## Connections
- [[directLine()]] - `calls` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[pointsLine()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74