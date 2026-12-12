---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L614"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .resize()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:614](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:614)

```text
  private resize() {
    const { clientWidth: w, clientHeight: h } = this.canvas.parentElement!;
    if (!w || !h) return;
    this.renderer.setSize(w, h, false);
    const half = 1.12 * this.radius();
    const [x, y] = w > h ? [(half * w) / h, half] : [half, (half * h) / w];
    Object.assign(this.camera, { left: -x, right: x, top: y, bottom: -y });
    this.camera.updateProjectionMatrix();
    this.controls.update();
    this.moved();
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-constructor()]] - `calls` [EXTRACTED]
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-look()_3]] - `calls` [EXTRACTED]
- [[dot-moved()]] - `calls` [EXTRACTED]
- [[dot-radius()_3]] - `calls` [EXTRACTED]
- [[dot-setCamera()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98