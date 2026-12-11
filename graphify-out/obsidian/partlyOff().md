---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 107"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# partlyOff()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:195](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:195)

```text
export const partlyOff = (off: Off, group: string) => [...off].some((k) => k.startsWith(group + '/'));
```
<!-- context:end -->

## Connections
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[shownOf()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107