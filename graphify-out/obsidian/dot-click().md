---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L646"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .click()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:646](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:646)

```text
  private click(e: PointerEvent) {
    const r = this.canvas.getBoundingClientRect();
    const at = new THREE.Vector2(((e.clientX - r.left) / r.width) * 2 - 1, 1 - ((e.clientY - r.top) / r.height) * 2);
    this.camera.updateMatrixWorld();
    let onMap: Vec | null = null;
    let seen: Seen | null | undefined;
    if (!this.map && this.hidden.faces.size && this.solid?.visible) {
      // The engine's ray would stop at what is hidden: the triangles tell what is seen instead.
      const ray = new THREE.Raycaster();
      ray.setFromCamera(at, this.camera);
      const u = this.cutUniforms;
      const hit = ray.intersectObject(this.solid).find((h) => !u.cutting.value || u.cutNormal.value.dot(h.point) >= u.cutAt.value);
      seen = hit ? { point: hit.point.toArray() as Vec, patch: this.patchOf[hit.face!.a]! } : null;
      // The inside of a wall behind a cut stands for the material at the cut: the engine's.
      if (hit && u.cutting.value && hit.face!.normal.dot(ray.ray.direction) > 0) seen = undefined;
    }
    if (this.map) {
      // The map is triangles: they are what was measured, so the click is followed in them.
      const ray = new THREE.Raycaster();
      ray.setFromCamera(at, this.camera);
      const u = this.cutUniforms;
      const hit = ray.intersectObject(this.map).find((h) => !u.cutting.value || u.cutNormal.value.dot(h.point) >= u.cutAt.value);
      onMap = hit ? (hit.point.toArray() as Vec) : null;
    }
    const origin = new THREE.Vector3(at.x, at.y, -1).unproject(this.camera).toArray() as Vec;
    this.onClick({ origin, direction: this.direction() }, onMap, seen);
  }
```
<!-- context:end -->

## Connections
- [[dot-constructor()]] - `calls` [EXTRACTED]
- [[dot-direction()_2]] - `calls` [EXTRACTED]
- [[dot-onClick()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98