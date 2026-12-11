---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setMap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:176](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:176)

```text
  setMap(r: Unpacked | null) {
    this.remove(this.map);
    this.map = null;
    if (r) {
      const g = new THREE.BufferGeometry();
      const n = r.arrays.value!.length;
      const value = new Float32Array(2 * n);  // how far off, and 1 where that is not known
      for (let i = 0; i < n; ++i) {
        value[2 * i] = r.arrays.value![i]!;
        value[2 * i + 1] = r.arrays.bound![i]! <= 0.01 ? 0 : 1;
      }
      g.setAttribute('position', new THREE.BufferAttribute(r.arrays.points as Float32Array, 3));
      g.setAttribute('off', new THREE.BufferAttribute(value, 2));
      g.setIndex(new THREE.BufferAttribute(r.arrays.triangles as Uint32Array, 1));
      this.map = this.add(new THREE.Mesh(g, this.material(
        'in vec2 off; out vec2 vOff; out vec3 vEye; void main() { vOff = off; place(); vEye = (viewMatrix * vec4(vPlace, 1.)).xyz; }',
        `in vec2 vOff; in vec3 vEye; uniform float range;
         void main() {
           cut();
           vec3 n = normalize(cross(dFdx(vEye), dFdy(vEye)));
           float t = clamp(vOff.x / range, -1., 1.);
           vec3 c = t < 0. ? mix(${glsl(RIGHT)}, ${glsl(LESS)}, -t) : mix(${glsl(RIGHT)}, ${glsl(MORE)}, t);
           if (vOff.y > 0.) c = chequer(${glsl(STATUS[2]!)});
           colour = vec4(lit(c, n.z < 0. ? -n : n), 1.);
         }`,
        { uniforms: { range: this.range }, polygonOffset: true, polygonOffsetFactor: 1, polygonOffsetUnits: 2 })));
    }
    this.show(this.shown);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_20]] - `calls` [EXTRACTED]
- [[dot-material()]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[dot-show()]] - `calls` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[glsl()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98