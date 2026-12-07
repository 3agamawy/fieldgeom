---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 133"
location: "L362"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:363-387](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:363)

```html
// ------------------------------------------------------------------------------------ drawing
const canvas = $('gl');
const gl = canvas.getContext('webgl2', { antialias: true, stencil: true });
let program = null;
function compile(type, source) {
  const s = gl.createShader(type);
  gl.shaderSource(s, source);
  gl.compileShader(s);
  if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s));
  return s;
}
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
uniform float nearer;
out vec3 col_a;
out vec3 col_b;
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `conceptually_related_to` [EXTRACTED]
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133