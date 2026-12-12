---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L496"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:496](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:496)

```text
  private trim() {
    const { faces, edge } = this.hidden;
    const drawn = { triangles: 0, edges: 0, points: 0 };
    if (this.solid) {
      const index = this.solid.geometry.index!;
      let n = 0;
      for (let i = 0; i < this.triangles.length; i += 3) {
        if (faces.has(this.patchOf[this.triangles[i]!]!)) continue;
        for (let k = 0; k < 3; ++k) index.array[n++] = this.triangles[i + k]!;
      }
      index.needsUpdate = true;
      this.solid.geometry.setDrawRange(0, n);
      drawn.triangles = n / 3;
    }
    if (this.edges) {
      const index = this.edges.geometry.index!;
      let n = 0;
      this.edgeOf.forEach((e, i) => {
        if (edge(e.instance, e.faces)) return;
        index.array[n++] = 2 * i;
        index.array[n++] = 2 * i + 1;
      });
      index.needsUpdate = true;
      this.edges.geometry.setDrawRange(0, n);
      drawn.edges = n / 2;
    }
    if (this.points) {
      const index = this.points.geometry.index!;
      let n = 0;
      for (let i = 0; i < this.pointPatch.length; ++i) {
        if (!faces.has(this.pointPatch[i]!)) index.array[n++] = i;
      }
      index.needsUpdate = true;
      this.points.geometry.setDrawRange(0, n);
      drawn.points = n;
    }
    this.rebake();
    this.canvas.dataset.drawn = JSON.stringify(drawn);  // for the browser test
  }
```
<!-- context:end -->

## Connections
- [[dot-rebake()]] - `calls` [EXTRACTED]
- [[dot-setHidden()]] - `calls` [EXTRACTED]
- [[dot-setOutline()]] - `calls` [EXTRACTED]
- [[dot-setPoints()]] - `calls` [EXTRACTED]
- [[dot-setSolid()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98