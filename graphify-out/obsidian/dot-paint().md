---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L544"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .paint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:544](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:544)

```text
  private paint() {
    const { part, face, instance, patches } = this.chosen;
    if (this.solid) {
      const colour = this.solid.geometry.getAttribute('color') as THREE.BufferAttribute;
      const table = new Map<number, [number, number, number]>();
      this.patchOf.forEach((p, i) => {
        let c = table.get(p);
        if (!c) table.set(p, (c = patches.has(p) ? PICKED : this.byFace ? hue(p) : PLAIN));
        colour.setXYZ(i, ...c);
      });
      colour.needsUpdate = true;
    }
    if (this.points) {
      const colour = this.points.geometry.getAttribute('color') as THREE.BufferAttribute;
      const table = new Map<number, [number, number, number]>();
      this.pointPatch.forEach((p, i) => {
        let c = table.get(p);
        if (!c) table.set(p, (c = patches.has(p) ? PICKED : this.byFace ? hue(p) : PLAIN));
        colour.setXYZ(i, ...c);
      });
      colour.needsUpdate = true;
    }
    this.rebake();
    if (this.edges) {
      const colour = this.edges.geometry.getAttribute('color') as THREE.BufferAttribute;
      const behind = (this.solid?.visible ?? false) || (this.points?.visible ?? false) || (this.direct?.visible ?? false) || this.map !== null;
      this.edgeOf.forEach((e, i) => {
        const on = part !== undefined && e.part === part && (instance === undefined || e.instance === instance) &&
                   (face === undefined || e.faces.includes(face));
        const c: Rgb = on ? PICKED : behind ? [0.07, 0.08, 0.1] : [0.62, 0.74, 0.92];
        colour.setXYZ(2 * i, ...c);
        colour.setXYZ(2 * i + 1, ...c);
      });
      colour.needsUpdate = true;
    }
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-choose()]] - `calls` [EXTRACTED]
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-rebake()]] - `calls` [EXTRACTED]
- [[dot-setColours()]] - `calls` [EXTRACTED]
- [[dot-setOutline()]] - `calls` [EXTRACTED]
- [[dot-setSolid()]] - `calls` [EXTRACTED]
- [[dot-show()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[hue()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98