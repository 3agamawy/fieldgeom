---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 98"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_98
---

# .setPoints()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[viewport.ts]] · [apps/web/src/viewport.ts:205](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts:205)

```text
  // Plan B: the points on the surface. Each is drawn by its piece: the flat disc of its footprint
  // that lies in the surface, cut off at the lines where its face ends (the engine's
  // view::on_piece). A pixel shows the piece that the line of sight through it meets, at the
  // depth where it meets it. One that is not certified is chequered.
  setPoints(r: Unpacked | null) {
    this.remove(this.points);
    this.points = null;
    if (r) {
      const g = new THREE.BufferGeometry();
      const places = r.arrays.points as Float32Array;
      const n = places.length / 3;
      const extent = new Float32Array(2 * n);
      for (let i = 0; i < n; ++i) {
        extent[2 * i] = r.arrays.footprint![i]!;
        extent[2 * i + 1] = r.arrays.status![i]!;
      }
      g.setAttribute('position', new THREE.BufferAttribute(places, 3));
      g.setAttribute('normal', new THREE.BufferAttribute(r.arrays.normals as Int8Array, 4, true));
      g.setAttribute('color', new THREE.BufferAttribute(new Float32Array(places.length), 3));
      g.setAttribute('extent', new THREE.BufferAttribute(extent, 2));
      // The two ends of each piece: which way, and how far. All zeros: no end.
      // (A service from before the pieces sends none: then every piece is its whole disc.)
      const ways = new THREE.InterleavedBuffer((r.arrays.ends as Int8Array | undefined) ?? new Int8Array(8 * n), 8);
      g.setAttribute('end0', new THREE.InterleavedBufferAttribute(ways, 4, 0, true));
      g.setAttribute('end1', new THREE.InterleavedBufferAttribute(ways, 4, 4, true));
      g.setAttribute('endsAt', new THREE.BufferAttribute((r.arrays.ends_at as Float32Array | undefined) ?? new Float32Array(2 * n), 2));
      g.setIndex(new THREE.BufferAttribute(new Uint32Array(n), 1));
      this.pointPatch = r.arrays.patch as Uint32Array;
      this.points = this.add(new THREE.Points(g, this.material(
        `in vec3 color; in vec2 extent; in vec4 end0; in vec4 end1; in vec2 endsAt; uniform float pixels;
         flat out vec3 vColour; flat out vec3 vNormal; flat out float vStatus; flat out float vReach; flat out float vSize;
         flat out float vDeep; flat out vec4 vEnd0; flat out vec4 vEnd1;
         void main() {
           vColour = color; vNormal = normalMatrix * normal.xyz; vStatus = extent.y; vReach = extent.x; place();
           // A square on the screen that holds the whole disc. The piece is found in it pixel by pixel.
           vSize = 2. * extent.x * pixels + 2.;
           gl_PointSize = vSize;
           // How much deeper a pixel is for a millimetre farther from the eye.
           vDeep = 0.5 * projectionMatrix[2][2];
           vEnd0 = vec4(mat3(viewMatrix) * end0.xyz, endsAt.x);
           vEnd1 = vec4(mat3(viewMatrix) * end1.xyz, endsAt.y);
         }`,
        `flat in vec3 vColour; flat in vec3 vNormal; flat in float vStatus; flat in float vReach; flat in float vSize;
         flat in float vDeep; flat in vec4 vEnd0; flat in vec4 vEnd1; uniform float pixels;
         void main() {
           vec3 n = normalize(vNormal);
           if (abs(n.z) < 1e-4) discard;  // seen from its edge
           // Where the line of sight through this pixel meets the plane of the disc, from the point, as the eye sees it.
           vec2 d = vec2(gl_PointCoord.x - 0.5, 0.5 - gl_PointCoord.y) * vSize / pixels;
           vec3 off = vec3(d, -dot(n.xy, d) / n.z);
           if (dot(off, off) > vReach * vReach) discard;
           if (dot(vEnd0.xyz, vEnd0.xyz) > 0.25 && dot(off, vEnd0.xyz) > vEnd0.w) discard;
           if (dot(vEnd1.xyz, vEnd1.xyz) > 0.25 && dot(off, vEnd1.xyz) > vEnd1.w) discard;
           if (cutting && dot(cutNormal, vPlace + off * mat3(viewMatrix)) < cutAt) discard;
           gl_FragDepth = clamp(gl_FragCoord.z + vDeep * off.z, 0., 1.);
           if (n.z < 0.) { if (!cutting) discard; colour = vec4(${glsl(CAP)}, 1.); return; }
           vec3 c = lit(vColour, n);
           colour = vec4(vStatus > 0.5 ? chequer(c) : c, 1.);
         }`,
        { uniforms: { pixels: this.pointScale } })));
      this.trim();
    }
    this.show(this.shown);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-material()]] - `calls` [EXTRACTED]
- [[dot-remove()]] - `calls` [EXTRACTED]
- [[dot-show()]] - `calls` [EXTRACTED]
- [[dot-trim()_1]] - `calls` [EXTRACTED]
- [[Unpacked_1]] - `references` [EXTRACTED]
- [[Viewport]] - `method` [EXTRACTED]
- [[glsl()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_98