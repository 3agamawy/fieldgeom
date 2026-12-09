---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L369"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .draw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:369](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:369)

```text
  draw() {
    if (this.asked) return;
    this.asked = true;
    requestAnimationFrame(() => {
      this.asked = false;
      this.renderer.render(this.scene, this.camera);
      this.cross.hidden = this.mark === null;
      if (this.mark) {
        const p = new THREE.Vector3(...this.mark).project(this.camera);
        this.cross.style.left = `${50 + 50 * p.x}%`;
        this.cross.style.top = `${50 - 50 * p.y}%`;
      }
    });
  }
```
<!-- context:end -->

## Connections
- [[dot-clear()_1]] - `calls` [EXTRACTED]
- [[dot-constructor()]] - `calls` [EXTRACTED]
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[dot-resize()_2]] - `calls` [EXTRACTED]
- [[dot-setCut()]] - `calls` [EXTRACTED]
- [[dot-setLook()]] - `calls` [EXTRACTED]
- [[dot-setMark()]] - `calls` [EXTRACTED]
- [[dot-setRange()]] - `calls` [EXTRACTED]
- [[dot-setSlice()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98