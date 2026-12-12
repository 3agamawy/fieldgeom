---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# Viewport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:42](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:42)

```text
export class Viewport {
  // `seen`: what is there with the hidden faces away. null: nothing. undefined: ask the engine.
  onClick: (ray: { origin: Vec; direction: Vec }, onMap: Vec | null, seen: Seen | null | undefined) => void = () => undefined;
  // The camera moved, or the picture changed its size: a picture made for one view is of the past.
  onMove: () => void = () => undefined;

  private renderer: THREE.WebGLRenderer;
  private scene = new THREE.Scene();
  private camera = new THREE.OrthographicCamera(-1, 1, 1, -1, 0.1, 10);
  private controls: OrbitControls;
  private box: [Vec, Vec] = [[0, 0, 0], [1, 1, 1]];
  private cutUniforms = {
    cutting: { value: false }, cutNormal: { value: new THREE.Vector3(0, 0, 1) }, cutAt: { value: 0 },
  };
  private range = { value: 0.1 };
  private sliceUniforms = { layer: { value: 0 }, outside: { value: false }, reach: { value: 1 }, stride: { value: 1 } };
  private edges: THREE.LineSegments | null = null;
  private edgeOf: { instance: number; part: number; faces: number[] }[] = [];  // per piece
  private solid: THREE.Mesh | null = null;
  // The other two ways to a picture (doc.ts): points on the surface, and one view from the field.
  private path: SurfacePath = 'mesh';
  private points: THREE.Points | null = null;
  private pointPatch: Uint32Array = new Uint32Array();
  private pointScale = { value: 1 };  // pixels to a millimetre
  private direct: THREE.Mesh<THREE.BufferGeometry, THREE.ShaderMaterial> | null = null;
  private directOf: { r: Unpacked; camera: DirectCamera } | null = null;
  private patchOf: Uint32Array = new Uint32Array();
  private triangles: Uint32Array = new Uint32Array();  // all of them, hidden or not
  private slicePatch: ArrayLike<number> = [];
  private hidden: Hidden = { faces: new Set(), places: new Set(), edge: () => false };
  private map: THREE.Mesh | null = null;
  private slice: THREE.Mesh<THREE.BufferGeometry, THREE.ShaderMaterial> | null = null;
  private mark: Vec | null = null;
  private asked = false;
  private byFace = true;
  private chosen: Chosen = { patches: new Set() };
  private shown = { solid: true, edges: true };
  private watcher: ResizeObserver;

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

  dispose() {
    this.watcher.disconnect();
    this.controls.dispose();
    this.clear();
    this.renderer.dispose();
    this.renderer.forceContextLoss();  // a browser allows only a few at a time
  }

  // ------------------------------------------------------------------------- what is drawn
  clear() {
    for (const x of [this.edges, this.solid, this.map, this.slice, this.points, this.direct]) this.remove(x);
    this.edges = this.solid = this.map = this.slice = this.points = this.direct = null;
    this.directOf = null;
    this.mark = null;
    this.draw();
  }
  private remove(x: THREE.Mesh | THREE.LineSegments | THREE.Points | null) {
    if (!x) return;
    this.scene.remove(x);
    x.geometry.dispose();
    const m = x.material as THREE.ShaderMaterial;
    for (const name of ['data', 'image', 'depth']) (m.uniforms[name]?.value as THREE.DataTexture | undefined)?.dispose();
```
*… 320 more lines: [apps/web/src/viewport.ts:42-441](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:42)*
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `method` [EXTRACTED]
- [[dot-bake()]] - `method` [EXTRACTED]
- [[dot-choose()]] - `method` [EXTRACTED]
- [[dot-clear()_1]] - `method` [EXTRACTED]
- [[dot-click()]] - `method` [EXTRACTED]
- [[dot-constructor()]] - `method` [EXTRACTED]
- [[dot-directCamera()]] - `method` [EXTRACTED]
- [[dot-direction()_2]] - `method` [EXTRACTED]
- [[dot-dispose()]] - `method` [EXTRACTED]
- [[dot-draw()_1]] - `method` [EXTRACTED]
- [[dot-getCamera()]] - `method` [EXTRACTED]
- [[dot-look()_3]] - `method` [EXTRACTED]
- [[dot-mask()]] - `method` [EXTRACTED]
- [[dot-material()]] - `method` [EXTRACTED]
- [[dot-moved()]] - `method` [EXTRACTED]
- [[dot-onClick()]] - `method` [EXTRACTED]
- [[dot-onMove()]] - `method` [EXTRACTED]
- [[dot-paint()]] - `method` [EXTRACTED]
- [[dot-radius()_3]] - `method` [EXTRACTED]
- [[dot-rebake()]] - `method` [EXTRACTED]
- [[dot-remove()]] - `method` [EXTRACTED]
- [[dot-resize()_2]] - `method` [EXTRACTED]
- [[dot-rows()]] - `method` [EXTRACTED]
- [[dot-setBox()]] - `method` [EXTRACTED]
- [[dot-setCamera()]] - `method` [EXTRACTED]
- [[dot-setColours()]] - `method` [EXTRACTED]
- [[dot-setCut()]] - `method` [EXTRACTED]
- [[dot-setDirect()]] - `method` [EXTRACTED]
- [[dot-setHidden()]] - `method` [EXTRACTED]
- [[dot-setLook()]] - `method` [EXTRACTED]
- [[dot-setMap()]] - `method` [EXTRACTED]
- [[dot-setMark()]] - `method` [EXTRACTED]
- [[dot-setOutline()]] - `method` [EXTRACTED]
- [[dot-setPath()]] - `method` [EXTRACTED]
- [[dot-setPoints()]] - `method` [EXTRACTED]
- [[dot-setRange()]] - `method` [EXTRACTED]
- [[dot-setSlice()]] - `method` [EXTRACTED]
- [[dot-setSolid()]] - `method` [EXTRACTED]
- [[dot-show()]] - `method` [EXTRACTED]
- [[dot-trim()_1]] - `method` [EXTRACTED]
- [[DirectCamera]] - `references` [EXTRACTED]
- [[Hidden]] - `references` [EXTRACTED]
- [[SurfacePath_1]] - `references` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[Vec]] - `references` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[viewport.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98