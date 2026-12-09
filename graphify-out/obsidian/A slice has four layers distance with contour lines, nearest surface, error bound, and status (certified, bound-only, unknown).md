---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 250"
location: "L421"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_250
---

# A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:421-425](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:421)

```html
void main() {
  if (dot(cut.xyz, at) > cut.w) discard;
  vec3 c = mod(run, 2.0 * dash) < dash ? col_a : col_b;
  colour = vec4(mix(c, force.rgb, force.a), 1.0);
}`;
```
<!-- context:end -->

## Connections
- [[A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered]] - `references` [EXTRACTED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_250