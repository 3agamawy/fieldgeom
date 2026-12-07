---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 162"
location: "L437"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_162
---

# A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:437-461](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:437)

```html
}`;
const SURFACE_FS = `#version 300 es
precision highp float;
in vec3 at, n, base;
uniform vec4 cut;
uniform float suspect;
out vec4 colour;
void main() {
  if (dot(cut.xyz, at) > cut.w) discard;
  vec3 m = normalize(gl_FrontFacing ? n : -n);
  float light = 0.34 + 0.50 * max(0.0, dot(m, normalize(vec3(-0.35, 0.55, 0.76)))) + 0.18 * max(0.0, m.z);
  vec3 c = base * light + 0.10 * pow(max(0.0, dot(m, normalize(vec3(-0.18, 0.29, 0.94)))), 30.0);
  if (suspect > 0.5 && mod(floor((gl_FragCoord.x + gl_FragCoord.y) / 4.0), 2.0) < 1.0) c = vec3(1.0, 0.25, 0.25);
  colour = vec4(c, 1.0);
}`;
let surfaceProgram = null;
const surfaceUniforms = {};
function link(vs, fs, names, into) {
  const p = gl.createProgram();
  gl.attachShader(p, compile(gl.VERTEX_SHADER, vs));
  gl.attachShader(p, compile(gl.FRAGMENT_SHADER, fs));
  gl.linkProgram(p);
  if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(p));
  names.forEach((n) => { into[n] = gl.getUniformLocation(p, n); });
  return p;
```
<!-- context:end -->

## Connections
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[F18 the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess]] - `rationale_for` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_162