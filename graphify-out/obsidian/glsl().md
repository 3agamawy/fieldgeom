---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 98"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# glsl()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:23](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:23)

```text
export const glsl = (c: Rgb) => `vec3(${c.map((x) => x.toFixed(5)).join(',')})`;
```
<!-- context:end -->

## Connections
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setPoints()]] - `calls` [EXTRACTED]
- [[dot-setSlice()]] - `calls` [EXTRACTED]
- [[dot-setSolid()]] - `calls` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98