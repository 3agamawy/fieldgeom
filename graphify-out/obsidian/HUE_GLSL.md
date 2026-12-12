---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 270"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
---

# HUE_GLSL

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:34](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:34)

```text
export const HUE_GLSL = `
vec3 hue(float n) {
  float h = fract(n * 0.61803398875);
  vec3 t = mod(vec3(0., 8., 4.) + h * 12., 12.);
  return 0.64 - 0.6 * 0.36 * max(vec3(-1.), min(min(t - 3., 9. - t), vec3(1.)));
}`;
```
<!-- context:end -->

## Connections
- [[look.ts]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270