---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L268"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setDirect()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:268](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:268)

```text
  // Plan A: the picture the engine made for `camera`, set in space where that camera stood. Each
  // pixel is as deep as its ray went, so the edges and the mark hide behind it as behind the solid.
  setDirect(r: Unpacked | null, camera?: DirectCamera) {
    this.remove(this.direct);
    this.direct = null;
    this.directOf = r && camera ? { r, camera } : null;
    if (r && camera) {
      const { right, up, back } = frame(camera);
      const tall = camera.height;
      const wide = (tall * camera.width) / camera.rows;
      const middle = 0.5 * (this.camera.near + this.camera.far);
      const at: number[] = [];
      for (const [a, b] of [[-0.5, 0.5], [0.5, 0.5], [0.5, -0.5], [-0.5, -0.5]] as const) {  // from the top left
        for (let k = 0; k < 3; ++k) at.push(camera.eye[k]! + a * wide * right[k]! + b * tall * up[k]! - middle * back[k]!);
      }
      const g = new THREE.BufferGeometry();
      g.setAttribute('position', new THREE.BufferAttribute(new Float32Array(at), 3));
      g.setAttribute('uv', new THREE.BufferAttribute(new Float32Array([0, 0, 1, 0, 1, 1, 0, 1]), 2));
      g.setIndex([0, 2, 1, 0, 3, 2]);
      const image = new THREE.DataTexture(this.bake(), camera.width, camera.rows, THREE.RGBAFormat, THREE.UnsignedByteType);
      // A pixel without a hit has no depth. It is not drawn, and it gets 0 here so that the shader needs no test for it.
      const deep = new Float32Array(r.arrays.t as Float32Array);
      // A pixel on the cut is marked by a depth below zero. The shader gives it the depth of the cut itself
      // under each pixel of the screen, which are finer than the picture's, and a hair more: so the field
      // drawn on the cut is seen in front of it everywhere, and not in a pattern of squares.
      const kinds = r.arrays.hit!;
      for (let i = 0; i < deep.length; ++i) {
        if (!Number.isFinite(deep[i]!)) deep[i] = 0;
        else if (kinds[i] === HIT.cut) deep[i] = -Math.max(deep[i]!, 1e-30);
      }
      const depth = new THREE.DataTexture(deep, camera.width, camera.rows, THREE.RedFormat, THREE.FloatType);
      image.needsUpdate = depth.needsUpdate = true;
      this.direct = this.add(new THREE.Mesh(g, this.material('out vec2 vUv; void main() { vUv = uv; place(); }', `
        precision highp sampler2D;
        in vec2 vUv;
        uniform sampler2D image, depth;
        uniform float near, far;
        void main() {
          ivec2 size = textureSize(image, 0);
          ivec2 c = clamp(ivec2(floor(vUv * vec2(size))), ivec2(0), size - 1);
          vec4 k = texelFetch(image, c, 0);
          // Where the ray of this pixel of the screen meets the cut. The camera looks along -back.
          vec3 back = vec3(viewMatrix[0][2], viewMatrix[1][2], viewMatrix[2][2]);
          float slope = dot(cutNormal, back);
          bool flat_on = abs(slope) > 1e-6;
          float met = 0.5 * (near + far) - (cutAt - dot(cutNormal, vPlace)) / (flat_on ? slope : 1.);
          float onCut = (met - near) / (far - near);
          float behind = onCut + 2. * fwidth(onCut) + 1e-5;
          if (k.a < 0.5) discard;
          float t = texelFetch(depth, c, 0).r;
          gl_FragDepth = clamp(t < 0. && cutting && flat_on ? behind : (abs(t) - near) / (far - near), 0., 1.);
          colour = vec4(k.rgb, 1.);
        }`, { uniforms: { image: { value: image }, depth: { value: depth }, near: { value: this.camera.near }, far: { value: this.camera.far } } })));
    }
    this.show(this.shown);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-bake()]] - `calls` [EXTRACTED]
- [[dot-material()]] - `calls` [EXTRACTED]
- [[dot-moved()]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[dot-show()]] - `calls` [EXTRACTED]
- [[DirectCamera]] - `references` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[frame()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98