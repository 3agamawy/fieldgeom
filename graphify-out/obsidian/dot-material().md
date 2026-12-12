---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .material()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:129](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:129)

```text
  private material(vertex: string, fragment: string, more: THREE.ShaderMaterialParameters = {}) {
    return new THREE.ShaderMaterial({
      glslVersion: THREE.GLSL3, side: THREE.DoubleSide, ...more,
      uniforms: { ...this.cutUniforms, ...more.uniforms },
      vertexShader: PLACE_GLSL + vertex,
      fragmentShader: CUT_GLSL + LIGHT_GLSL + HUE_GLSL + '\nout vec4 colour;\n' + fragment,
    });
  }
```
<!-- context:end -->

## Connections
- [[dot-setDirect()]] - `calls` [EXTRACTED]
- [[dot-setMap()]] - `calls` [EXTRACTED]
- [[dot-setOutline()]] - `calls` [EXTRACTED]
- [[dot-setPoints()]] - `calls` [EXTRACTED]
- [[dot-setSlice()]] - `calls` [EXTRACTED]
- [[dot-setSolid()]] - `calls` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98