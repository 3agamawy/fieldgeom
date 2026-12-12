---
source_file: "apps/web/src/viewport.ts"
type: "code"
community: "Community 270"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
---

# viewport.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/viewport.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/viewport.ts) · 673 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-10 · `26946cb1b` · viewer: parts and faces can be switched off and on in the picture
- 2026-12-09 · `3f84a12b6` · Tabs keep their view, and finished solids survive a reload (viewer fixes, item 7)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// The picture: the outline, the solid, a cut and a map, drawn with three.js. It draws what the
// engine computed and measures nothing: a click leaves here as a ray.
```

> [!abstract]- Full source (673 lines)
> ```text
> // The picture: the outline, the solid, a cut and a map, drawn with three.js. It draws what the
> // engine computed and measures nothing: a click leaves here as a ray.
> import * as THREE from 'three';
> import { OrbitControls } from 'three/examples/jsm/controls/OrbitControls.js';
>
> import type { DirectCamera, Instance, OutlinePart, SliceRequest, Unpacked, Vec } from './data.ts';
> import { HIT, directCamera, directImage, frame } from './doc.ts';
> import type { SurfacePath } from './doc.ts';
> import { BOUND, CAP, HUE_GLSL, INSIDE, LESS, MORE, OUTSIDE, PICKED, PLAIN, RIGHT, STATUS, glsl, hue } from './look.ts';
> import type { Hidden, Rgb } from './look.ts';
>
> export type Layer = 'distance' | 'bound' | 'face' | 'status';
> export const LAYERS: Layer[] = ['distance', 'bound', 'face', 'status'];
> export interface Cut { point: Vec; normal: Vec }  // the side the normal points to is kept
> export interface Chosen { part?: number; face?: number; instance?: number; patches: Set<number> }
> // What is seen at a click while faces are hidden: a place close to the surface, and its face.
> export interface Seen { point: Vec; patch: number }
> export interface Camera { position: number[]; target: number[]; up: number[]; zoom: number; near: number; far: number }
>
> const CUT_GLSL = `
> uniform bool cutting;
> uniform vec3 cutNormal;
> uniform float cutAt;
> in vec3 vPlace;
> void cut() { if (cutting && dot(cutNormal, vPlace) < cutAt) discard; }`;
> const LIGHT_GLSL = `
> vec3 lit(vec3 base, vec3 n) {
>   float light = 0.34 + 0.50 * max(0., dot(n, normalize(vec3(-.35, .55, .76)))) + 0.18 * max(0., n.z);
>   return base * light + 0.08 * pow(max(0., dot(n, normalize(vec3(-.18, .29, .94)))), 30.);
> }
> vec3 chequer(vec3 c) {
>   vec2 p = floor(gl_FragCoord.xy / 5.);
>   return mod(p.x + p.y, 2.) < 1. ? c : c * 0.72;
> }`;
> const PLACE_GLSL = `
> out vec3 vPlace;
> void place() {
>   vPlace = (modelMatrix * vec4(position, 1.)).xyz;
>   gl_Position = projectionMatrix * viewMatrix * vec4(vPlace, 1.);
> }`;
>
> export class Viewport {
>   // `seen`: what is there with the hidden faces away. null: nothing. undefined: ask the engine.
>   onClick: (ray: { origin: Vec; direction: Vec }, onMap: Vec | null, seen: Seen | null | undefined) => void = () => undefined;
>   // The camera moved, or the picture changed its size: a picture made for one view is of the past.
>   onMove: () => void = () => undefined;
>
>   private renderer: THREE.WebGLRenderer;
>   private scene = new THREE.Scene();
>   private camera = new THREE.OrthographicCamera(-1, 1, 1, -1, 0.1, 10);
>   private controls: OrbitControls;
>   private box: [Vec, Vec] = [[0, 0, 0], [1, 1, 1]];
>   private cutUniforms = {
>     cutting: { value: false }, cutNormal: { value: new THREE.Vector3(0, 0, 1) }, cutAt: { value: 0 },
>   };
>   private range = { value: 0.1 };
>   private sliceUniforms = { layer: { value: 0 }, outside: { value: false }, reach: { value: 1 }, stride: { value: 1 } };
>   private edges: THREE.LineSegments | null = null;
>   private edgeOf: { instance: number; part: number; faces: number[] }[] = [];  // per piece
>   private solid: THREE.Mesh | null = null;
>   // The other two ways to a picture (doc.ts): points on the surface, and one view from the field.
>   private path: SurfacePath = 'mesh';
>   private points: THREE.Points | null = null;
>   private pointPatch: Uint32Array = new Uint32Array();
>   private pointScale = { value: 1 };  // pixels to a millimetre
>   private direct: THREE.Mesh<THREE.BufferGeometry, THREE.ShaderMaterial> | null = null;
>   private directOf: { r: Unpacked; camera: DirectCamera } | null = null;
>   private patchOf: Uint32Array = new Uint32Array();
>   private triangles: Uint32Array = new Uint32Array();  // all of them, hidden or not
>   private slicePatch: ArrayLike<number> = [];
>   private hidden: Hidden = { faces: new Set(), places: new Set(), edge: () => false };
>   private map: THREE.Mesh | null = null;
>   private slice: THREE.Mesh<THREE.BufferGeometry, THREE.ShaderMaterial> | null = null;
>   private mark: Vec | null = null;
>   private asked = false;
>   private byFace = true;
>   private chosen: Chosen = { patches: new Set() };
>   private shown = { solid: true, edges: true };
>   private watcher: ResizeObserver;
>
>   constructor(private canvas: HTMLCanvasElement, private cross: HTMLElement) {
>     this.renderer = new THREE.WebGLRenderer({ canvas, antialias: true });
>     this.renderer.setClearColor(0x14171c);
>     this.renderer.setPixelRatio(window.devicePixelRatio);
>     this.camera.up.set(0, 0, 1);
>     this.controls = new OrbitControls(this.camera, canvas);
>     this.controls.zoomToCursor = true;
>     this.controls.addEventListener('change', () => { this.moved(); this.draw(); });
>     this.watcher = new ResizeObserver(() => this.resize());
>     this.watcher.observe(canvas.parentElement!);
>     let down: [number, number] | null = null;
>     canvas.addEventListener('pointerdown', (e) => { down = e.button === 0 ? [e.clientX, e.clientY] : null; });
>     canvas.addEventListener('pointerup', (e) => {
>       if (down && Math.hypot(e.clientX - down[0], e.clientY - down[1]) < 4) this.click(e);
>       down = null;
>     });
>     this.resize();
>   }
>
>   dispose() {
>     this.watcher.disconnect();
>     this.controls.dispose();
>     this.clear();
>     this.renderer.dispose();
>     this.renderer.forceContextLoss();  // a browser allows only a few at a time
>   }
>
>   // ------------------------------------------------------------------------- what is drawn
>   clear() {
>     for (const x of [this.edges, this.solid, this.map, this.slice, this.points, this.direct]) this.remove(x);
>     this.edges = this.solid = this.map = this.slice = this.points = this.direct = null;
>     this.directOf = null;
>     this.mark = null;
>     this.draw();
>   }
>   private remove(x: THREE.Mesh | THREE.LineSegments | THREE.Points | null) {
>     if (!x) return;
>     this.scene.remove(x);
>     x.geometry.dispose();
>     const m = x.material as THREE.ShaderMaterial;
>     for (const name of ['data', 'image', 'depth']) (m.uniforms[name]?.value as THREE.DataTexture | undefined)?.dispose();
>     m.dispose();
>   }
>   private add<T extends THREE.Object3D>(x: T): T {
>     x.frustumCulled = false;
>     this.scene.add(x);
>     return x;
>   }
>   private material(vertex: string, fragment: string, more: THREE.ShaderMaterialParameters = {}) {
>     return new THREE.ShaderMaterial({
>       glslVersion: THREE.GLSL3, side: THREE.DoubleSide, ...more,
>       uniforms: { ...this.cutUniforms, ...more.uniforms },
>       vertexShader: PLACE_GLSL + vertex,
>       fragmentShader: CUT_GLSL + LIGHT_GLSL + HUE_GLSL + '\nout vec4 colour;\n' + fragment,
>     });
>   }
>
>   setOutline(parts: OutlinePart[], instances: Instance[]) {
>     this.remove(this.edges);
>     const places: number[] = [];
>     this.edgeOf = [];
>     instances.forEach((inst, instance) => {
>       const m = inst.matrix;
>       const put = (p: number[], i: number) => {
>         for (let k = 0; k < 3; ++k) {
>           places.push(m[k]! + p[i]! * m[3 + k]! + p[i + 1]! * m[6 + k]! + p[i + 2]! * m[9 + k]!);
>         }
>       };
>       for (const e of parts[inst.part]!.edges) {
>         for (let i = 0; i + 5 < e.points.length; i += 3) {
>           put(e.points, i);
>           put(e.points, i + 3);
>           this.edgeOf.push({ instance, part: inst.part, faces: e.faces });
>         }
>       }
>     });
>     const g = new THREE.BufferGeometry();
>     g.setAttribute('position', new THREE.BufferAttribute(new Float32Array(places), 3));
>     g.setAttribute('color', new THREE.BufferAttribute(new Float32Array(places.length), 3));
>     g.setIndex(new THREE.BufferAttribute(new Uint32Array(2 * this.edgeOf.length), 1));
>     this.edges = this.add(new THREE.LineSegments(g, this.material(
>       'in vec3 color; flat out vec3 vColour; void main() { vColour = color; place(); }',
>       'flat in vec3 vColour; void main() { cut(); colour = vec4(vColour, 1.); }')));
>     this.trim();
>     this.paint();
>   }
>
>   setSolid(r: Unpacked | null) {
>     this.remove(this.solid);
>     this.solid = null;
>     if (r) {
>       const g = new THREE.BufferGeometry();
>       const points = r.arrays.points as Float32Array;
>       g.setAttribute('position', new THREE.BufferAttribute(points, 3));
>       g.setAttribute('normal', new THREE.BufferAttribute(r.arrays.normals as Int8Array, 4, true));
>       g.setAttribute('color', new THREE.BufferAttribute(new Float32Array(points.length), 3));
>       this.triangles = r.arrays.triangles as Uint32Array;
>       g.setIndex(new THREE.BufferAttribute(this.triangles.slice(), 1));
>       this.patchOf = r.arrays.patch as Uint32Array;
>       // Where a cut opens the part, the first thing behind the cut is the inside of a wall: painted
>       // flat it looks like the cut face it stands for.
>       this.solid = this.add(new THREE.Mesh(g, this.material(
>         `in vec3 color; flat out vec3 vColour; out vec3 vNormal;
>          void main() { vColour = color; vNormal = normalMatrix * normal.xyz; place(); }`,
>         `flat in vec3 vColour; in vec3 vNormal;
>          void main() {
>            cut();
>            vec3 n = normalize(vNormal);
>            if (!gl_FrontFacing && cutting) colour = vec4(${glsl(CAP)}, 1.);
>            else colour = vec4(lit(vColour, gl_FrontFacing ? n : -n), 1.);
>          }`,
>         { polygonOffset: true, polygonOffsetFactor: 1, polygonOffsetUnits: 2 })));
>       this.trim();
>     }
>     this.paint();
>   }
>
>   // Which of the three ways is on the screen. The others keep what they have.
>   setPath(path: SurfacePath) { this.path = path; this.show(this.shown); }
>
>   // Plan B: the points on the surface. Each is drawn by its piece: the flat disc of its footprint
>   // that lies in the surface, cut off at the lines where its face ends (the engine's
>   // view::on_piece). A pixel shows the piece that the line of sight through it meets, at the
>   // depth where it meets it. One that is not certified is chequered.
>   setPoints(r: Unpacked | null) {
>     this.remove(this.points);
>     this.points = null;
>     if (r) {
>       const g = new THREE.BufferGeometry();
>       const places = r.arrays.points as Float32Array;
>       const n = places.length / 3;
>       const extent = new Float32Array(2 * n);
>       for (let i = 0; i < n; ++i) {
>         extent[2 * i] = r.arrays.footprint![i]!;
>         extent[2 * i + 1] = r.arrays.status![i]!;
>       }
>       g.setAttribute('position', new THREE.BufferAttribute(places, 3));
>       g.setAttribute('normal', new THREE.BufferAttribute(r.arrays.normals as Int8Array, 4, true));
>       g.setAttribute('color', new THREE.BufferAttribute(new Float32Array(places.length), 3));
>       g.setAttribute('extent', new THREE.BufferAttribute(extent, 2));
>       // The two ends of each piece: which way, and how far. All zeros: no end.
>       // (A service from before the pieces sends none: then every piece is its whole disc.)
>       const ways = new THREE.InterleavedBuffer((r.arrays.ends as Int8Array | undefined) ?? new Int8Array(8 * n), 8);
>       g.setAttribute('end0', new THREE.InterleavedBufferAttribute(ways, 4, 0, true));
>       g.setAttribute('end1', new THREE.InterleavedBufferAttribute(ways, 4, 4, true));
>       g.setAttribute('endsAt', new THREE.BufferAttribute((r.arrays.ends_at as Float32Array | undefined) ?? new Float32Array(2 * n), 2));
>       g.setIndex(new THREE.BufferAttribute(new Uint32Array(n), 1));
>       this.pointPatch = r.arrays.patch as Uint32Array;
>       this.points = this.add(new THREE.Points(g, this.material(
>         `in vec3 color; in vec2 extent; in vec4 end0; in vec4 end1; in vec2 endsAt; uniform float pixels;
>          flat out vec3 vColour; flat out vec3 vNormal; flat out float vStatus; flat out float vReach; flat out float vSize;
>          flat out float vDeep; flat out vec4 vEnd0; flat out vec4 vEnd1;
>          void main() {
>            vColour = color; vNormal = normalMatrix * normal.xyz; vStatus = extent.y; vReach = extent.x; place();
>            // A square on the screen that holds the whole disc. The piece is found in it pixel by pixel.
>            vSize = 2. * extent.x * pixels + 2.;
>            gl_PointSize = vSize;
>            // How much deeper a pixel is for a millimetre farther from the eye.
>            vDeep = 0.5 * projectionMatrix[2][2];
>            vEnd0 = vec4(mat3(viewMatrix) * end0.xyz, endsAt.x);
>            vEnd1 = vec4(mat3(viewMatrix) * end1.xyz, endsAt.y);
>          }`,
>         `flat in vec3 vColour; flat in vec3 vNormal; flat in float vStatus; flat in float vReach; flat in float vSize;
>          flat in float vDeep; flat in vec4 vEnd0; flat in vec4 vEnd1; uniform float pixels;
>          void main() {
>            vec3 n = normalize(vNormal);
>            if (abs(n.z) < 1e-4) discard;  // seen from its edge
>            // Where the line of sight through this pixel meets the plane of the disc, from the point, as the eye sees it.
>            vec2 d = vec2(gl_PointCoord.x - 0.5, 0.5 - gl_PointCoord.y) * vSize / pixels;
>            vec3 off = vec3(d, -dot(n.xy, d) / n.z);
>            if (dot(off, off) > vReach * vReach) discard;
>            if (dot(vEnd0.xyz, vEnd0.xyz) > 0.25 && dot(off, vEnd0.xyz) > vEnd0.w) discard;
>            if (dot(vEnd1.xyz, vEnd1.xyz) > 0.25 && dot(off, vEnd1.xyz) > vEnd1.w) discard;
>            if (cutting && dot(cutNormal, vPlace + off * mat3(viewMatrix)) < cutAt) discard;
>            gl_FragDepth = clamp(gl_FragCoord.z + vDeep * off.z, 0., 1.);
>            if (n.z < 0.) { if (!cutting) discard; colour = vec4(${glsl(CAP)}, 1.); return; }
>            vec3 c = lit(vColour, n);
>            colour = vec4(vStatus > 0.5 ? chequer(c) : c, 1.);
>          }`,
>         { uniforms: { pixels: this.pointScale } })));
>       this.trim();
>     }
>     this.show(this.shown);
>   }
>
>   // Plan A: the picture the engine made for `camera`, set in space where that camera stood. Each
>   // pixel is as deep as its ray went, so the edges and the mark hide behind it as behind the solid.
>   setDirect(r: Unpacked | null, camera?: DirectCamera) {
>     this.remove(this.direct);
>     this.direct = null;
>     this.directOf = r && camera ? { r, camera } : null;
>     if (r && camera) {
>       const { right, up, back } = frame(camera);
>       const tall = camera.height;
>       const wide = (tall * camera.width) / camera.rows;
>       const middle = 0.5 * (this.camera.near + this.camera.far);
>       const at: number[] = [];
>       for (const [a, b] of [[-0.5, 0.5], [0.5, 0.5], [0.5, -0.5], [-0.5, -0.5]] as const) {  // from the top left
>         for (let k = 0; k < 3; ++k) at.push(camera.eye[k]! + a * wide * right[k]! + b * tall * up[k]! - middle * back[k]!);
>       }
>       const g = new THREE.BufferGeometry();
>       g.setAttribute('position', new THREE.BufferAttribute(new Float32Array(at), 3));
>       g.setAttribute('uv', new THREE.BufferAttribute(new Float32Array([0, 0, 1, 0, 1, 1, 0, 1]), 2));
>       g.setIndex([0, 2, 1, 0, 3, 2]);
>       const image = new THREE.DataTexture(this.bake(), camera.width, camera.rows, THREE.RGBAFormat, THREE.UnsignedByteType);
>       // A pixel without a hit has no depth. It is not drawn, and it gets 0 here so that the shader needs no test for it.
>       const deep = new Float32Array(r.arrays.t as Float32Array);
>       // A pixel on the cut is marked by a depth below zero. The shader gives it the depth of the cut itself
>       // under each pixel of the screen, which are finer than the picture's, and a hair more: so the field
>       // drawn on the cut is seen in front of it everywhere, and not in a pattern of squares.
>       const kinds = r.arrays.hit!;
>       for (let i = 0; i < deep.length; ++i) {
>         if (!Number.isFinite(deep[i]!)) deep[i] = 0;
>         else if (kinds[i] === HIT.cut) deep[i] = -Math.max(deep[i]!, 1e-30);
>       }
>       const depth = new THREE.DataTexture(deep, camera.width, camera.rows, THREE.RedFormat, THREE.FloatType);
>       image.needsUpdate = depth.needsUpdate = true;
>       this.direct = this.add(new THREE.Mesh(g, this.material('out vec2 vUv; void main() { vUv = uv; place(); }', `
>         precision highp sampler2D;
>         in vec2 vUv;
>         uniform sampler2D image, depth;
>         uniform float near, far;
>         void main() {
>           ivec2 size = textureSize(image, 0);
>           ivec2 c = clamp(ivec2(floor(vUv * vec2(size))), ivec2(0), size - 1);
>           vec4 k = texelFetch(image, c, 0);
>           // Where the ray of this pixel of the screen meets the cut. The camera looks along -back.
>           vec3 back = vec3(viewMatrix[0][2], viewMatrix[1][2], viewMatrix[2][2]);
>           float slope = dot(cutNormal, back);
>           bool flat_on = abs(slope) > 1e-6;
>           float met = 0.5 * (near + far) - (cutAt - dot(cutNormal, vPlace)) / (flat_on ? slope : 1.);
>           float onCut = (met - near) / (far - near);
>           float behind = onCut + 2. * fwidth(onCut) + 1e-5;
>           if (k.a < 0.5) discard;
>           float t = texelFetch(depth, c, 0).r;
>           gl_FragDepth = clamp(t < 0. && cutting && flat_on ? behind : (abs(t) - near) / (far - near), 0., 1.);
>           colour = vec4(k.rgb, 1.);
>         }`, { uniforms: { image: { value: image }, depth: { value: depth }, near: { value: this.camera.near }, far: { value: this.camera.far } } })));
>     }
>     this.show(this.shown);
>   }
>   // The colours of the direct picture, as the choice and the switches are now.
>   private bake(): Uint8ClampedArray {
>     const { r, camera } = this.directOf!;
>     return directImage(r, camera, { byFace: this.byFace, picked: this.chosen.patches, hidden: this.hidden.faces });
>   }
>   private rebake() {
>     const texture = this.direct?.material.uniforms.image?.value as THREE.DataTexture | undefined;
>     if (!texture || !this.directOf) return;
>     (texture.image.data as Uint8ClampedArray).set(this.bake());
>     texture.needsUpdate = true;
>   }
>   // The camera the engine needs for a picture of what the screen shows, `rows` pixels high.
>   directCamera(rows: number): DirectCamera {
>     const c = this.camera;
>     return directCamera(this.getCamera(), (c.top - c.bottom) / c.zoom, (c.right - c.left) / (c.top - c.bottom), rows);
>   }
>   // How many pixels high the picture on the screen is.
>   rows(): number { return this.canvas.parentElement!.clientHeight; }
>   private moved() {
>     // A direct picture is of one view: after a move it is taken away until the next one comes.
>     if (this.direct) this.setDirect(null);
>     this.onMove();
>   }
>
>   setMap(r: Unpacked | null) {
>     this.remove(this.map);
>     this.map = null;
>     if (r) {
>       const g = new THREE.BufferGeometry();
>       const n = r.arrays.value!.length;
>       const value = new Float32Array(2 * n);  // how far off, and 1 where that is not known
>       for (let i = 0; i < n; ++i) {
>         value[2 * i] = r.arrays.value![i]!;
>         value[2 * i + 1] = r.arrays.bound![i]! <= 0.01 ? 0 : 1;
>       }
>       g.setAttribute('position', new THREE.BufferAttribute(r.arrays.points as Float32Array, 3));
>       g.setAttribute('off', new THREE.BufferAttribute(value, 2));
>       g.setIndex(new THREE.BufferAttribute(r.arrays.triangles as Uint32Array, 1));
>       this.map = this.add(new THREE.Mesh(g, this.material(
>         'in vec2 off; out vec2 vOff; out vec3 vEye; void main() { vOff = off; place(); vEye = (viewMatrix * vec4(vPlace, 1.)).xyz; }',
>         `in vec2 vOff; in vec3 vEye; uniform float range;
>          void main() {
>            cut();
>            vec3 n = normalize(cross(dFdx(vEye), dFdy(vEye)));
>            float t = clamp(vOff.x / range, -1., 1.);
>            vec3 c = t < 0. ? mix(${glsl(RIGHT)}, ${glsl(LESS)}, -t) : mix(${glsl(RIGHT)}, ${glsl(MORE)}, t);
>            if (vOff.y > 0.) c = chequer(${glsl(STATUS[2]!)});
>            colour = vec4(lit(c, n.z < 0. ? -n : n), 1.);
>          }`,
>         { uniforms: { range: this.range }, polygonOffset: true, polygonOffsetFactor: 1, polygonOffsetUnits: 2 })));
>     }
>     this.show(this.shown);
>   }
>   setRange(mm: number) { this.range.value = mm; this.draw(); }
>
>   // The cut itself, and the field on it.
>   setCut(cut: Cut | null) {
>     const u = this.cutUniforms;
>     u.cutting.value = cut !== null;
>     if (cut) {
>       u.cutNormal.value.set(...cut.normal);
>       u.cutAt.value = u.cutNormal.value.dot(new THREE.Vector3(...cut.point)) - 1e-5 * this.radius();
>     } else {
>       this.remove(this.slice);
>       this.slice = null;
>     }
>     this.draw();
>   }
>   setLook(look: { layer: Layer; outside: boolean; reach: number; step: number }) {
>     this.sliceUniforms.layer.value = LAYERS.indexOf(look.layer);
>     this.sliceUniforms.outside.value = look.outside;
>     this.sliceUniforms.reach.value = look.reach;
>     this.sliceUniforms.stride.value = look.step;
>     this.draw();
>   }
>   setSlice(s: SliceRequest | null, r: Unpacked | null) {
>     if (!s || !r) {
>       this.remove(this.slice);
>       this.slice = null;
>       this.draw();
>       return;
>     }
>     const n = s.nx * s.ny;
>     const data = new Float32Array(4 * n);
>     for (let i = 0; i < n; ++i) {
>       data[4 * i] = r.arrays.value![i]!;
>       data[4 * i + 1] = Math.min(r.arrays.bound![i]!, 3e38);
>       data[4 * i + 2] = r.arrays.status![i]!;
>     }
>     this.slicePatch = r.arrays.patch!;
>     this.mask(data);
>     const texture = new THREE.DataTexture(data, s.nx, s.ny, THREE.RGBAFormat, THREE.FloatType);
>     texture.needsUpdate = true;
>     const g = new THREE.BufferGeometry();
>     const at: number[] = [];
>     for (const [a, b] of [[-0.5, -0.5], [0.5, -0.5], [0.5, 0.5], [-0.5, 0.5]] as const) {
>       for (let k = 0; k < 3; ++k) at.push(s.origin[k]! + a * s.width * s.u[k]! + b * s.height * s.v[k]!);
>     }
>     g.setAttribute('position', new THREE.BufferAttribute(new Float32Array(at), 3));
>     g.setAttribute('uv', new THREE.BufferAttribute(new Float32Array([0, 0, 1, 0, 1, 1, 0, 1]), 2));
>     g.setIndex([0, 1, 2, 0, 2, 3]);
>     const material = this.material('out vec2 vUv; void main() { vUv = uv; place(); }', `
>       precision highp sampler2D;
>       in vec2 vUv;
>       uniform sampler2D data;
>       uniform int layer;
>       uniform bool outside;
>       uniform float reach, stride;
>       void main() {
>         ivec2 size = textureSize(data, 0);
>         vec2 g = vUv * vec2(size - 1);
>         ivec2 c = clamp(ivec2(floor(g)), ivec2(0), size - 2);
>         vec2 f = g - vec2(c);
>         vec4 a = texelFetch(data, c, 0), b = texelFetch(data, c + ivec2(1, 0), 0);
>         vec4 d = texelFetch(data, c + ivec2(0, 1), 0), e = texelFetch(data, c + ivec2(1, 1), 0);
>         vec4 near = texelFetch(data, ivec2(floor(g + 0.5)), 0);
>         float v = mix(mix(a.x, b.x, f.x), mix(d.x, e.x, f.x), f.y);
>         float worst = max(max(a.z, b.z), max(d.z, e.z));
>         float width = fwidth(v), steps = fwidth(v / stride);
>         if (near.w < 0.) discard;  // of a part that is hidden
>         bool known = abs(near.x) > near.y || near.y < 1.;
>         if (!outside && v > 0. && known) discard;
>         vec3 k;
>         if (layer == 0) {
>           float t = sqrt(min(1., abs(v) / reach));
>           k = v < 0. ? mix(${glsl(INSIDE[0])}, ${glsl(INSIDE[1])}, t) : mix(${glsl(OUTSIDE[0])}, ${glsl(OUTSIDE[1])}, t);
>           if (worst > 0.) {
>             // The distance is a lower bound at best. The side is known unless the bound swallows it.
>             k = chequer(known ? (v < 0. ? ${glsl(INSIDE[0])} : ${glsl(OUTSIDE[0])}) * 0.8 : ${glsl(STATUS[2]!)});
>           } else {
>             float line = abs(fract(v / stride - 0.5) - 0.5) / max(steps, 1e-9);
>             k = mix(k * 0.62, k, smoothstep(0.3, 1.2, line));
>             k = mix(vec3(1.), k, smoothstep(0.6, 1.6, abs(v) / max(width, 1e-12)));
>           }
>         } else if (layer == 1) {
>           k = near.y > 1e30 ? chequer(${glsl(STATUS[2]!)})
>             : mix(${glsl(BOUND[0])}, ${glsl(BOUND[1])}, clamp((log(max(near.y, 1e-30)) / log(10.) + 15.) / 12., 0., 1.));
>         } else if (layer == 2) {
>           k = near.w > 0. ? hue(near.w) : ${glsl(STATUS[2]!)};
>         } else {
>           k = near.z < 0.5 ? ${glsl(STATUS[0]!)} : near.z < 1.5 ? ${glsl(STATUS[1]!)} : ${glsl(STATUS[2]!)};
>         }
>         colour = vec4(k, 1.);
>       }`, {
>       uniforms: { data: { value: texture }, ...this.sliceUniforms },
>       polygonOffset: true, polygonOffsetFactor: -1, polygonOffsetUnits: -2,
>     });
>     this.remove(this.slice);
>     this.slice = this.add(new THREE.Mesh(g, material));
>     this.draw();
>   }
>
>   show(what: { solid: boolean; edges: boolean }) {
>     this.shown = what;
>     const on = what.solid && !this.map;
>     if (this.solid) this.solid.visible = on && this.path === 'mesh';
>     if (this.points) this.points.visible = on && this.path === 'witnesses';
>     if (this.direct) this.direct.visible = on && this.path === 'direct';
>     if (this.edges) this.edges.visible = what.edges;
>     this.paint();
>   }
>   setColours(byFace: boolean) { this.byFace = byFace; this.paint(); }
>   choose(chosen: Chosen) { this.chosen = chosen; this.paint(); }
>   // Faces that are hidden are left out of the triangles and the edges, and parts out of the cut.
>   setHidden(hidden: Hidden) {
>     this.hidden = hidden;
>     this.trim();
>     const texture = this.slice?.material.uniforms.data?.value as THREE.DataTexture | undefined;
>     if (texture) {
>       this.mask(texture.image.data as Float32Array);
>       texture.needsUpdate = true;
>     }
>     this.draw();
>   }
>   private trim() {
>     const { faces, edge } = this.hidden;
>     const drawn = { triangles: 0, edges: 0, points: 0 };
>     if (this.solid) {
>       const index = this.solid.geometry.index!;
>       let n = 0;
>       for (let i = 0; i < this.triangles.length; i += 3) {
>         if (faces.has(this.patchOf[this.triangles[i]!]!)) continue;
>         for (let k = 0; k < 3; ++k) index.array[n++] = this.triangles[i + k]!;
>       }
>       index.needsUpdate = true;
>       this.solid.geometry.setDrawRange(0, n);
>       drawn.triangles = n / 3;
>     }
>     if (this.edges) {
>       const index = this.edges.geometry.index!;
>       let n = 0;
>       this.edgeOf.forEach((e, i) => {
>         if (edge(e.instance, e.faces)) return;
>         index.array[n++] = 2 * i;
>         index.array[n++] = 2 * i + 1;
>       });
>       index.needsUpdate = true;
>       this.edges.geometry.setDrawRange(0, n);
>       drawn.edges = n / 2;
>     }
>     if (this.points) {
>       const index = this.points.geometry.index!;
>       let n = 0;
>       for (let i = 0; i < this.pointPatch.length; ++i) {
>         if (!faces.has(this.pointPatch[i]!)) index.array[n++] = i;
>       }
>       index.needsUpdate = true;
>       this.points.geometry.setDrawRange(0, n);
>       drawn.points = n;
>     }
>     this.rebake();
>     this.canvas.dataset.drawn = JSON.stringify(drawn);  // for the browser test
>   }
>   private mask(data: Float32Array) {
>     const { places } = this.hidden;
>     for (let i = 0; 4 * i < data.length; ++i) {
>       const p = this.slicePatch[i]!;
>       data[4 * i + 3] = places.has(p) ? -1 : p;
>     }
>   }
>   setMark(p: Vec | null) { this.mark = p; this.draw(); }
>
>   private paint() {
>     const { part, face, instance, patches } = this.chosen;
>     if (this.solid) {
>       const colour = this.solid.geometry.getAttribute('color') as THREE.BufferAttribute;
>       const table = new Map<number, [number, number, number]>();
>       this.patchOf.forEach((p, i) => {
>         let c = table.get(p);
>         if (!c) table.set(p, (c = patches.has(p) ? PICKED : this.byFace ? hue(p) : PLAIN));
>         colour.setXYZ(i, ...c);
>       });
>       colour.needsUpdate = true;
>     }
>     if (this.points) {
>       const colour = this.points.geometry.getAttribute('color') as THREE.BufferAttribute;
>       const table = new Map<number, [number, number, number]>();
>       this.pointPatch.forEach((p, i) => {
>         let c = table.get(p);
>         if (!c) table.set(p, (c = patches.has(p) ? PICKED : this.byFace ? hue(p) : PLAIN));
>         colour.setXYZ(i, ...c);
>       });
>       colour.needsUpdate = true;
>     }
>     this.rebake();
>     if (this.edges) {
>       const colour = this.edges.geometry.getAttribute('color') as THREE.BufferAttribute;
>       const behind = (this.solid?.visible ?? false) || (this.points?.visible ?? false) || (this.direct?.visible ?? false) || this.map !== null;
>       this.edgeOf.forEach((e, i) => {
>         const on = part !== undefined && e.part === part && (instance === undefined || e.instance === instance) &&
>                    (face === undefined || e.faces.includes(face));
>         const c: Rgb = on ? PICKED : behind ? [0.07, 0.08, 0.1] : [0.62, 0.74, 0.92];
>         colour.setXYZ(2 * i, ...c);
>         colour.setXYZ(2 * i + 1, ...c);
>       });
>       colour.needsUpdate = true;
>     }
>     this.draw();
>   }
>
>   // ------------------------------------------------------------------------- looking
>   private radius() {
>     const [lo, hi] = this.box;
>     return 0.5 * Math.hypot(hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]) || 1;
>   }
>   setBox(box: [Vec, Vec]) { this.box = box; this.look([1, -1.4, 0.9]); }
>   look(from: Vec | null) {  // null: the same way, everything in the picture
>     const centre = new THREE.Vector3(...this.box[0]).add(new THREE.Vector3(...this.box[1])).multiplyScalar(0.5);
>     const way = from ? new THREE.Vector3(...from) : this.camera.position.clone().sub(this.controls.target);
>     const r = this.radius();
>     this.controls.target.copy(centre);
>     this.camera.position.copy(centre).addScaledVector(way.normalize(), 10 * r);
>     this.camera.near = 0.1 * r;
>     this.camera.far = 20 * r;
>     this.camera.zoom = 1;
>     this.resize();
>   }
>   // The way the viewer looks, from the eye to the part.
>   direction(): Vec { return this.camera.getWorldDirection(new THREE.Vector3()).toArray() as Vec; }
>   // Where the camera is, to come back to it.
>   getCamera(): Camera {
>     const c = this.camera;
>     return { position: c.position.toArray(), target: this.controls.target.toArray(), up: c.up.toArray(), zoom: c.zoom, near: c.near, far: c.far };
>   }
>   setCamera(saved: Camera) {
>     this.camera.position.fromArray(saved.position);
>     this.controls.target.fromArray(saved.target);
>     this.camera.up.fromArray(saved.up);
>     Object.assign(this.camera, { zoom: saved.zoom, near: saved.near, far: saved.far });
>     this.resize();
>   }
>
>   private resize() {
>     const { clientWidth: w, clientHeight: h } = this.canvas.parentElement!;
>     if (!w || !h) return;
>     this.renderer.setSize(w, h, false);
>     const half = 1.12 * this.radius();
>     const [x, y] = w > h ? [(half * w) / h, half] : [half, (half * h) / w];
>     Object.assign(this.camera, { left: -x, right: x, top: y, bottom: -y });
>     this.camera.updateProjectionMatrix();
>     this.controls.update();
>     this.moved();
>     this.draw();
>   }
>   draw() {
>     if (this.asked) return;
>     this.asked = true;
>     requestAnimationFrame(() => {
>       this.asked = false;
>       const c = this.camera;
>       this.pointScale.value = (this.renderer.domElement.height * c.zoom) / (c.top - c.bottom);
>       this.renderer.render(this.scene, this.camera);
>       // For the browser test, and for anyone who asks the page where it looks from.
>       const { position, target, up, zoom } = this.getCamera();
>       this.canvas.dataset.camera = JSON.stringify({ position, target, up, zoom });
>       this.cross.hidden = this.mark === null;
>       if (this.mark) {
>         const p = new THREE.Vector3(...this.mark).project(this.camera);
>         this.cross.style.left = `${50 + 50 * p.x}%`;
>         this.cross.style.top = `${50 - 50 * p.y}%`;
>       }
>     });
>   }
>
>   private click(e: PointerEvent) {
>     const r = this.canvas.getBoundingClientRect();
>     const at = new THREE.Vector2(((e.clientX - r.left) / r.width) * 2 - 1, 1 - ((e.clientY - r.top) / r.height) * 2);
>     this.camera.updateMatrixWorld();
>     let onMap: Vec | null = null;
>     let seen: Seen | null | undefined;
>     if (!this.map && this.hidden.faces.size && this.solid?.visible) {
>       // The engine's ray would stop at what is hidden: the triangles tell what is seen instead.
>       const ray = new THREE.Raycaster();
>       ray.setFromCamera(at, this.camera);
>       const u = this.cutUniforms;
>       const hit = ray.intersectObject(this.solid).find((h) => !u.cutting.value || u.cutNormal.value.dot(h.point) >= u.cutAt.value);
>       seen = hit ? { point: hit.point.toArray() as Vec, patch: this.patchOf[hit.face!.a]! } : null;
>       // The inside of a wall behind a cut stands for the material at the cut: the engine's.
>       if (hit && u.cutting.value && hit.face!.normal.dot(ray.ray.direction) > 0) seen = undefined;
>     }
>     if (this.map) {
>       // The map is triangles: they are what was measured, so the click is followed in them.
>       const ray = new THREE.Raycaster();
>       ray.setFromCamera(at, this.camera);
>       const u = this.cutUniforms;
>       const hit = ray.intersectObject(this.map).find((h) => !u.cutting.value || u.cutNormal.value.dot(h.point) >= u.cutAt.value);
>       onMap = hit ? (hit.point.toArray() as Vec) : null;
>     }
>     const origin = new THREE.Vector3(at.x, at.y, -1).unproject(this.camera).toArray() as Vec;
>     this.onClick({ origin, direction: this.direction() }, onMap, seen);
>   }
> }
> ```
<!-- context:end -->

## Connections
- [[BOUND_2]] - `imports` [EXTRACTED]
- [[CAP]] - `imports` [EXTRACTED]
- [[Camera_1]] - `contains` [EXTRACTED]
- [[Chosen_1]] - `contains` [EXTRACTED]
- [[Cut_1]] - `contains` [EXTRACTED]
- [[DirectCamera]] - `imports` [EXTRACTED]
- [[HIT_5]] - `imports` [EXTRACTED]
- [[HUE_GLSL]] - `imports` [EXTRACTED]
- [[Hidden]] - `imports` [EXTRACTED]
- [[INSIDE_2]] - `imports` [EXTRACTED]
- [[Instance_1]] - `imports` [EXTRACTED]
- [[LAYERS]] - `contains` [EXTRACTED]
- [[LESS_1]] - `imports` [EXTRACTED]
- [[Layer]] - `contains` [EXTRACTED]
- [[MORE_1]] - `imports` [EXTRACTED]
- [[OUTSIDE_2]] - `imports` [EXTRACTED]
- [[OutlinePart]] - `imports` [EXTRACTED]
- [[PICKED]] - `imports` [EXTRACTED]
- [[PLAIN_3]] - `imports` [EXTRACTED]
- [[RIGHT]] - `imports` [EXTRACTED]
- [[Rgb]] - `imports` [EXTRACTED]
- [[STATUS_10]] - `imports` [EXTRACTED]
- [[Seen_3]] - `contains` [EXTRACTED]
- [[SliceRequest_1]] - `imports` [EXTRACTED]
- [[SurfacePath_1]] - `imports` [EXTRACTED]
- [[Unpacked_1]] - `imports` [EXTRACTED]
- [[Vec]] - `imports` [EXTRACTED]
- [[Viewport]] - `contains` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[directCamera()]] - `imports` [EXTRACTED]
- [[directImage()]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports_from` [EXTRACTED]
- [[frame()_1]] - `imports` [EXTRACTED]
- [[glsl()]] - `imports` [EXTRACTED]
- [[hue()]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[three]] - `imports_from` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270