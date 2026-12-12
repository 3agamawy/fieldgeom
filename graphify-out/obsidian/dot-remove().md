---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .remove()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:116](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:116)

```text
  private remove(x: THREE.Mesh | THREE.LineSegments | THREE.Points | null) {
    if (!x) return;
    this.scene.remove(x);
    x.geometry.dispose();
    const m = x.material as THREE.ShaderMaterial;
    for (const name of ['data', 'image', 'depth']) (m.uniforms[name]?.value as THREE.DataTexture | undefined)?.dispose();
    m.dispose();
  }
```
<!-- context:end -->

## Connections
- [[dot-clear()_1]] - `calls` [EXTRACTED]
- [[dot-setCut()]] - `calls` [EXTRACTED]
- [[dot-setDirect()]] - `calls` [EXTRACTED]
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setOutline()]] - `calls` [EXTRACTED]
- [[dot-setPoints()]] - `calls` [EXTRACTED]
- [[dot-setSlice()]] - `calls` [EXTRACTED]
- [[dot-setSolid()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98