---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setOutline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:126](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:126)

```text
  setOutline(parts: OutlinePart[], instances: Instance[]) {
    this.remove(this.edges);
    const places: number[] = [];
    this.edgeOf = [];
    instances.forEach((inst, instance) => {
      const m = inst.matrix;
      const put = (p: number[], i: number) => {
        for (let k = 0; k < 3; ++k) {
          places.push(m[k]! + p[i]! * m[3 + k]! + p[i + 1]! * m[6 + k]! + p[i + 2]! * m[9 + k]!);
        }
      };
      for (const e of parts[inst.part]!.edges) {
        for (let i = 0; i + 5 < e.points.length; i += 3) {
          put(e.points, i);
          put(e.points, i + 3);
          this.edgeOf.push({ instance, part: inst.part, faces: e.faces });
        }
      }
    });
    const g = new THREE.BufferGeometry();
    g.setAttribute('position', new THREE.BufferAttribute(new Float32Array(places), 3));
    g.setAttribute('color', new THREE.BufferAttribute(new Float32Array(places.length), 3));
    g.setIndex(new THREE.BufferAttribute(new Uint32Array(2 * this.edgeOf.length), 1));
    this.edges = this.add(new THREE.LineSegments(g, this.material(
      'in vec3 color; flat out vec3 vColour; void main() { vColour = color; place(); }',
      'flat in vec3 vColour; void main() { cut(); colour = vec4(vColour, 1.); }')));
    this.trim();
    this.paint();
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_20]] - `calls` [EXTRACTED]
- [[dot-material()]] - `calls` [EXTRACTED]
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[dot-trim()_1]] - `calls` [EXTRACTED]
- [[Instance_1]] - `references` [EXTRACTED]
- [[OutlinePart]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98