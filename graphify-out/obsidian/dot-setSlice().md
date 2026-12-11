---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setSlice()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:237](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:237)

```text
  setSlice(s: SliceRequest | null, r: Unpacked | null) {
    if (!s || !r) {
      this.remove(this.slice);
      this.slice = null;
      this.draw();
      return;
    }
    const n = s.nx * s.ny;
    const data = new Float32Array(4 * n);
    for (let i = 0; i < n; ++i) {
      data[4 * i] = r.arrays.value![i]!;
      data[4 * i + 1] = Math.min(r.arrays.bound![i]!, 3e38);
      data[4 * i + 2] = r.arrays.status![i]!;
    }
    this.slicePatch = r.arrays.patch!;
    this.mask(data);
    const texture = new THREE.DataTexture(data, s.nx, s.ny, THREE.RGBAFormat, THREE.FloatType);
    texture.needsUpdate = true;
    const g = new THREE.BufferGeometry();
    const at: number[] = [];
    for (const [a, b] of [[-0.5, -0.5], [0.5, -0.5], [0.5, 0.5], [-0.5, 0.5]] as const) {
      for (let k = 0; k < 3; ++k) at.push(s.origin[k]! + a * s.width * s.u[k]! + b * s.height * s.v[k]!);
    }
    g.setAttribute('position', new THREE.BufferAttribute(new Float32Array(at), 3));
    g.setAttribute('uv', new THREE.BufferAttribute(new Float32Array([0, 0, 1, 0, 1, 1, 0, 1]), 2));
    g.setIndex([0, 1, 2, 0, 2, 3]);
    const material = this.material('out vec2 vUv; void main() { vUv = uv; place(); }', `
      precision highp sampler2D;
      in vec2 vUv;
      uniform sampler2D data;
      uniform int layer;
      uniform bool outside;
      uniform float reach, stride;
      void main() {
        ivec2 size = textureSize(data, 0);
        vec2 g = vUv * vec2(size - 1);
        ivec2 c = clamp(ivec2(floor(g)), ivec2(0), size - 2);
        vec2 f = g - vec2(c);
        vec4 a = texelFetch(data, c, 0), b = texelFetch(data, c + ivec2(1, 0), 0);
        vec4 d = texelFetch(data, c + ivec2(0, 1), 0), e = texelFetch(data, c + ivec2(1, 1), 0);
        vec4 near = texelFetch(data, ivec2(floor(g + 0.5)), 0);
        float v = mix(mix(a.x, b.x, f.x), mix(d.x, e.x, f.x), f.y);
        float worst = max(max(a.z, b.z), max(d.z, e.z));
        float width = fwidth(v), steps = fwidth(v / stride);
        if (near.w < 0.) discard;  // of a part that is hidden
        bool known = abs(near.x) > near.y || near.y < 1.;
        if (!outside && v > 0. && known) discard;
        vec3 k;
        if (layer == 0) {
          float t = sqrt(min(1., abs(v) / reach));
          k = v < 0. ? mix(${glsl(INSIDE[0])}, ${glsl(INSIDE[1])}, t) : mix(${glsl(OUTSIDE[0])}, ${glsl(OUTSIDE[1])}, t);
          if (worst > 0.) {
            // The distance is a lower bound at best. The side is known unless the bound swallows it.
            k = chequer(known ? (v < 0. ? ${glsl(INSIDE[0])} : ${glsl(OUTSIDE[0])}) * 0.8 : ${glsl(STATUS[2]!)});
          } else {
            float line = abs(fract(v / stride - 0.5) - 0.5) / max(steps, 1e-9);
            k = mix(k * 0.62, k, smoothstep(0.3, 1.2, line));
            k = mix(vec3(1.), k, smoothstep(0.6, 1.6, abs(v) / max(width, 1e-12)));
          }
        } else if (layer == 1) {
          k = near.y > 1e30 ? chequer(${glsl(STATUS[2]!)})
            : mix(${glsl(BOUND[0])}, ${glsl(BOUND[1])}, clamp((log(max(near.y, 1e-30)) / log(10.) + 15.) / 12., 0., 1.));
        } else if (layer == 2) {
          k = near.w > 0. ? hue(near.w) : ${glsl(STATUS[2]!)};
        } else {
          k = near.z < 0.5 ? ${glsl(STATUS[0]!)} : near.z < 1.5 ? ${glsl(STATUS[1]!)} : ${glsl(STATUS[2]!)};
        }
        colour = vec4(k, 1.);
      }`, {
      uniforms: { data: { value: texture }, ...this.sliceUniforms },
      polygonOffset: true, polygonOffsetFactor: -1, polygonOffsetUnits: -2,
    });
    this.remove(this.slice);
    this.slice = this.add(new THREE.Mesh(g, material));
    this.draw();
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_21]] - `calls` [EXTRACTED]
- [[dot-draw()_1]] - `calls` [EXTRACTED]
- [[dot-mask()]] - `calls` [EXTRACTED]
- [[dot-material()]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[SliceRequest_1]] - `references` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[glsl()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98