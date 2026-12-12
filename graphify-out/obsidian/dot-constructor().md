---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .constructor()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:81](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:81)

```text
  constructor(private canvas: HTMLCanvasElement, private cross: HTMLElement) {
    this.renderer = new THREE.WebGLRenderer({ canvas, antialias: true });
    this.renderer.setClearColor(0x14171c);
    this.renderer.setPixelRatio(window.devicePixelRatio);
    this.camera.up.set(0, 0, 1);
    this.controls = new OrbitControls(this.camera, canvas);
    this.controls.zoomToCursor = true;
    this.controls.addEventListener('change', () => { this.moved(); this.draw(); });
    this.watcher = new ResizeObserver(() => this.resize());
    this.watcher.observe(canvas.parentElement!);
    let down: [number, number] | null = null;
    canvas.addEventListener('pointerdown', (e) => { down = e.button === 0 ? [e.clientX, e.clientY] : null; });
    canvas.addEventListener('pointerup', (e) => {
      if (down && Math.hypot(e.clientX - down[0], e.clientY - down[1]) < 4) this.click(e);
      down = null;
    });
    this.resize();
  }
```
<!-- context:end -->

## Connections
- [[dot-click()]] - `calls` [EXTRACTED]
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-moved()]] - `calls` [EXTRACTED]
- [[dot-resize()_2]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98