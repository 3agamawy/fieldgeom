---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 272"
location: "L396"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_272
---

# Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:396-420](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:396)

```html
  vec4 pa = view * vec4(a, 1.0);
  vec4 pb = view * vec4(b, 1.0);
  vec2 dir = (pb.xy - pa.xy) * half_size;
  float len = length(dir);
  vec2 normal = len > 1e-6 ? vec2(-dir.y, dir.x) / len : vec2(0.0, 1.0);
  vec2 lengthwise = len > 1e-6 ? dir / len : vec2(1.0, 0.0);
  vec4 p = mix(pa, pb, corner.x);
  p.xy += (normal * corner.y + lengthwise * (corner.x * 2.0 - 1.0)) * width * 0.5 / half_size;
  p.z -= nearer;  // a line lies on the surface: it is drawn a little in front of it
  gl_Position = p;
  at = mix(a, b, corner.x);
  col_a = colourA.rgb;
  col_b = colourB.rgb;
  run = mix(along.x, along.y, corner.x) * px_per_mm;
}`;
const FS = `#version 300 es
precision highp float;
in vec3 col_a;
in vec3 col_b;
in vec3 at;
in float run;
uniform float dash;
uniform vec4 force;
uniform vec4 cut;
out vec4 colour;
```
<!-- context:end -->

## Connections
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[F13 slices in fg view 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model]] - `references` [INFERRED]
- [[P2 criterion 24 every sampled slice value equals the probe at the same point, bit for bit]] - `references` [INFERRED]
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [EXTRACTED]
- [[plan_slices()]] - `shares_data_with` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_272