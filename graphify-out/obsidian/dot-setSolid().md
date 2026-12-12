---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L168"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setSolid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:168](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:168)

```text
  setSolid(r: Unpacked | null) {
    this.remove(this.solid);
    this.solid = null;
    if (r) {
      const g = new THREE.BufferGeometry();
      const points = r.arrays.points as Float32Array;
      g.setAttribute('position', new THREE.BufferAttribute(points, 3));
      g.setAttribute('normal', new THREE.BufferAttribute(r.arrays.normals as Int8Array, 4, true));
      g.setAttribute('color', new THREE.BufferAttribute(new Float32Array(points.length), 3));
      this.triangles = r.arrays.triangles as Uint32Array;
      g.setIndex(new THREE.BufferAttribute(this.triangles.slice(), 1));
      this.patchOf = r.arrays.patch as Uint32Array;
      // Where a cut opens the part, the first thing behind the cut is the inside of a wall: painted
      // flat it looks like the cut face it stands for.
      this.solid = this.add(new THREE.Mesh(g, this.material(
        `in vec3 color; flat out vec3 vColour; out vec3 vNormal;
         void main() { vColour = color; vNormal = normalMatrix * normal.xyz; place(); }`,
        `flat in vec3 vColour; in vec3 vNormal;
         void main() {
           cut();
           vec3 n = normalize(vNormal);
           if (!gl_FrontFacing && cutting) colour = vec4(${glsl(CAP)}, 1.);
           else colour = vec4(lit(vColour, gl_FrontFacing ? n : -n), 1.);
         }`,
        { polygonOffset: true, polygonOffsetFactor: 1, polygonOffsetUnits: 2 })));
      this.trim();
    }
    this.paint();
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-material()]] - `calls` [EXTRACTED]
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[dot-trim()_1]] - `calls` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[glsl()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98