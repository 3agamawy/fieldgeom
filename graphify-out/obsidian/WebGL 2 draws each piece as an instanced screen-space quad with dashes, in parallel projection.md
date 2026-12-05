---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "View Page and Decisions"
location: "L250"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:250-274](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:250)

```html
const VS = `#version 300 es
layout(location=0) in vec2 corner;
layout(location=1) in vec3 a;
layout(location=2) in vec3 b;
layout(location=3) in vec2 along;
layout(location=4) in vec4 colourA;
layout(location=5) in vec4 colourB;
uniform mat4 view;
uniform vec2 half_size;
uniform float width;
uniform float px_per_mm;
out vec3 col_a;
out vec3 col_b;
out float run;
void main() {
  vec4 pa = view * vec4(a, 1.0);
  vec4 pb = view * vec4(b, 1.0);
  vec2 dir = (pb.xy - pa.xy) * half_size;
  float len = length(dir);
  vec2 normal = len > 1e-6 ? vec2(-dir.y, dir.x) / len : vec2(0.0, 1.0);
  vec2 lengthwise = len > 1e-6 ? dir / len : vec2(1.0, 0.0);
  vec4 p = mix(pa, pb, corner.x);
  p.xy += (normal * corner.y + lengthwise * (corner.x * 2.0 - 1.0)) * width * 0.5 / half_size;
  gl_Position = p;
  col_a = colourA.rgb;
```
<!-- context:end -->

## Connections
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_and_Decisions