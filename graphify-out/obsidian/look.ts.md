---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 270"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
---

# look.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/look.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts) · 242 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `26946cb1b` · viewer: parts and faces can be switched off and on in the picture
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// Colours, numbers and the tree: everything that can be tested without a screen.
```

> [!abstract]- Full source (242 lines)
> ```text
> // Colours, numbers and the tree: everything that can be tested without a screen.
> import type { FaceNumbers, Instance, Patch, Seam, Vec } from './data.ts';
>
> export type Rgb = [number, number, number];  // each from 0 to 1
>
> const hex = (s: string): Rgb => [0, 2, 4].map((i) => parseInt(s.slice(i, i + 2), 16) / 255) as Rgb;
>
> // Distance in a cut: blue inside, brown outside, pale at the surface.
> export const INSIDE: [Rgb, Rgb] = [hex('a9c6f7'), hex('163482')];
> export const OUTSIDE: [Rgb, Rgb] = [hex('fae0b8'), hex('8c3a16')];
> // Error bound: one hue, light means larger. From 1e-15 to 1e-3 mm.
> export const BOUND: [Rgb, Rgb] = [hex('123a40'), hex('b5f2ea')];
> // The map against an STL: blue is too little material, orange is too much, grey is right.
> export const LESS = hex('3f7fe0');
> export const RIGHT = hex('c9ccd1');
> export const MORE = hex('e0702a');
> export const STATUS: Rgb[] = [hex('46a874'), hex('e2aa3c'), hex('70747e')];
> export const CAP = hex('8d97a8');
> export const PICKED = hex('ffd24a');
> export const PLAIN = hex('aab4c3');
>
> export const css = (c: Rgb) => `rgb(${c.map((x) => Math.round(255 * x)).join(',')})`;
> export const glsl = (c: Rgb) => `vec3(${c.map((x) => x.toFixed(5)).join(',')})`;
>
> // A colour per number, far from that of its neighbours. GLSL below gives the same.
> export function hue(n: number): Rgb {
>   const h = (n * 0.61803398875) % 1;
>   const f = (k: number) => {
>     const t = (k + h * 12) % 12;
>     return 0.64 - 0.6 * 0.36 * Math.max(-1, Math.min(t - 3, 9 - t, 1));
>   };
>   return [f(0), f(8), f(4)];
> }
> export const HUE_GLSL = `
> vec3 hue(float n) {
>   float h = fract(n * 0.61803398875);
>   vec3 t = mod(vec3(0., 8., 4.) + h * 12., 12.);
>   return 0.64 - 0.6 * 0.36 * max(vec3(-1.), min(min(t - 3., 9. - t), vec3(1.)));
> }`;
>
> export function niceStep(x: number): number {  // 1, 2 or 5 times a power of ten, near x
>   if (!(x > 0)) return 1;
>   const p = 10 ** Math.floor(Math.log10(x));
>   const m = x / p;
>   return (m < 1.5 ? 1 : m < 3.5 ? 2 : m < 7.5 ? 5 : 10) * p;
> }
>
> // A length in mm: places as they come, at most `digits` behind the point, tiny ones as a power.
> export function mm(v: number | null | undefined, digits = 6): string {
>   if (v === null || v === undefined || !Number.isFinite(v)) return 'none';
>   if (v !== 0 && Math.abs(v) < 0.5 * 10 ** -digits) return v.toExponential(1);
>   return String(Number(v.toFixed(digits)));
> }
> // An error bound, with two digits. Never rounded down.
> export function bound(v: number | null | undefined): string {
>   if (v === null || v === undefined || !Number.isFinite(v)) return 'none';
>   if (v <= 0) return '0 mm';
>   const p = 10 ** (Math.floor(Math.log10(v)) - 1);
>   let up = Math.ceil(v / p) * p;
>   while (Number(up.toPrecision(2)) < v) up += 0.5 * p;
>   const n = Number(up.toPrecision(2));
>   return (n < 1e-4 ? n.toExponential(1) : String(n)) + ' mm';
> }
> export const point = (p: Vec, digits = 6) => p.map((x) => mm(Math.abs(x) < 5e-13 ? 0 : x, digits)).join(',  ');
>
> // A seam of the file (plans/VIEWER_FIXES.md, item 5): its edge, its faces and its gap, in mm to the
> // nanometre, a smaller gap as a power of ten.
> export function seamLine(s: Seam, part?: string): string {
>   const [a, b] = s.faces;
>   const faces = b !== undefined ? ` between faces #${a} and #${b}` : a !== undefined ? ` of face #${a}` : '';
>   const gap = s.gap < 5e-10 ? s.gap.toExponential(1) : s.gap.toFixed(9).replace(/\.?0+$/, '');
>   return `${part ? part + ': ' : ''}edge #${s.edge}${faces}: ${gap} mm`;
> }
>
> // The numbers of a picked face as lines for the panel (plans/VIEWER_FIXES.md, item 10): its
> // surface, its edges and its neighbours. Read only: nothing here names a chamfer or a round.
> export function faceLines(f: FaceNumbers): string[] {
>   const s = f.surface;
>   if (!s) return [];
>   const len = (v: number | undefined) => mm(v) + ' mm';
>   const axis = s.axis ? `Axis through ${point(s.axis.point)} along ${point(s.axis.direction)}` : '';
>   const out: string[] = [];
>   switch (s.kind) {
>     case 'plane':
>       out.push(`Plane through ${point(s.point!)}, facing ${point(s.normal!)}`);
>       break;
>     case 'cylinder':
>       out.push(`Cylinder, radius ${len(s.radius)}, diameter ${len(s.diameter)}`, axis);
>       break;
>     case 'cone': {
>       const ends = s.radii_at_ends ? `, radii ${len(s.radii_at_ends[0])} and ${len(s.radii_at_ends[1])} at its ends` : '';
>       out.push(`Cone, half angle ${mm(s.half_angle_degrees)}°${ends}`, axis + (s.apex ? `, apex at ${point(s.apex)}` : ''));
>       break;
>     }
>     case 'sphere':
>       out.push(`Sphere, radius ${len(s.radius)}, diameter ${len(s.diameter)}, centre ${point(s.centre!)}`);
>       break;
>     case 'torus':
>       out.push(`Torus, radii ${len(s.major_radius)} and ${len(s.minor_radius)}`, axis);
>       break;
>     case 'b_spline':
>       out.push(`B-spline surface${s.degrees ? `, degrees ${s.degrees[0]} and ${s.degrees[1]}` : ''}` +
>         `${s.counts ? `, ${s.counts[0]} by ${s.counts[1]} control points` : ''}${s.rational ? ', with weights' : ''}`);
>       break;
>     case 'revolution':
>       out.push(`Surface of revolution${s.curve ? ` of a ${s.curve}` : ''}`, axis);
>       break;
>     case 'extrusion':
>       out.push(`Extruded${s.curve ? ` ${s.curve}` : ' curve'}${s.direction ? `, along ${point(s.direction)}` : ''}`);
>       break;
>     default:
>       out.push(`A ${s.kind} surface`);
>   }
>   if (f.edges?.length) {
>     out.push('Edges: ' + f.edges.map((e) => {
>       // On a design the diameter stands beside the radius: a design states its sizes as diameters.
>       const size = e.radius !== undefined ? ` radius ${len(e.radius)}${f.shape ? `, diameter ${len(e.diameter)}` : ''} (${len(e.length)} long)`
>         : e.length === undefined ? '' : e.measured_within !== undefined ? ` about ${len(e.length)} long` : ` ${len(e.length)} long`;
>       // An edge of a file has its number there. An edge of a design has none.
>       return `${e.kind}${e.id ? ` #${e.id}` : ''}${size}`;
>     }).join(', '));
>   }
>   if (f.neighbours?.length) {
>     out.push((f.shape ? 'Next to ' : 'Next to faces ') + f.neighbours.map((n) => n.id !== undefined
>       ? `#${n.id} (${n.surface})`
>       : `the ${n.side || n.surface} face of ${n.name || `${n.kind} ${n.node}`}`).join(', '));
>   }
>   if (f.placed) out.push("Moved from the part's own frame to the model's");
>   return out;
> }
>
> // The sizes of the shape behind a picked face of a design, as lines for the panel: what the design
> // states, each with the parameter that holds it, and the note of the feature that names the face.
> export function sizeLines(f: FaceNumbers): string[] {
>   if (!f.shape) return [];
>   const out: string[] = [];
>   const sizes = f.shape.sizes.filter((x) => x.value !== undefined)
>     .map((x) => `${x.what} ${mm(x.value)} mm${x.param ? ` (${x.param})` : ''}`);
>   const who = f.name || `${f.shape.kind} ${f.node}`;
>   if (sizes.length) out.push(`${who}: ${sizes.join(', ')}`);
>   if (f.shape.scale !== undefined) out.push(`Scaled by ${mm(f.shape.scale)} in the model`);
>   if (f.feature?.note) out.push(`${f.feature.name || f.feature.kind}: ${f.feature.note}`);
>   return out;
> }
>
> // Three numbers typed by a person, or null.
> export function readPoint(text: string): Vec | null {
>   const parts = text.trim().split(/[\s,;]+/);
>   const n = parts.map(Number);
>   return parts.length === 3 && parts.every((p) => p !== '') && n.every(Number.isFinite) ? (n as Vec) : null;
> }
>
> // The planes a cut along an axis uses: its own x and y are the two axes that follow.
> export function plane(axis: number, at: number, box: [Vec, Vec], points: number) {
>   const unit = (k: number): Vec => [0, 1, 2].map((i) => (i === k ? 1 : 0)) as Vec;
>   const [lo, hi] = box;
>   const size = hi.map((h, i) => h - lo[i]!);
>   const pad = 0.15 * Math.max(...size);
>   const u = (axis + 1) % 3;
>   const v = (axis + 2) % 3;
>   const width = size[u]! + 2 * pad;
>   const height = size[v]! + 2 * pad;
>   const step = Math.max(width, height) / (points - 1);
>   const origin = lo.map((l, i) => (i === axis ? at : 0.5 * (l + hi[i]!))) as Vec;
>   return {
>     origin, u: unit(u), v: unit(v), width, height,
>     nx: Math.max(2, Math.round(width / step) + 1), ny: Math.max(2, Math.round(height / step) + 1),
>   };
> }
>
> // The places of the parts as a tree. The file gives each place a path: "frame / bolt".
> export interface Branch { name: string; branches: Branch[]; places: { instance: number; name: string }[] }
> export function tree(instances: Instance[]): Branch {
>   const root: Branch = { name: '', branches: [], places: [] };
>   instances.forEach((place, instance) => {
>     const names = place.path.split(' / ');
>     let at = root;
>     for (const name of names.slice(0, -1)) {
>       let next = at.branches.find((b) => b.name === name);
>       if (!next) at.branches.push((next = { name, branches: [], places: [] }));
>       at = next;
>     }
>     at.places.push({ instance, name: names[names.length - 1]! });
>   });
>   return root;
> }
>
> // ------------------------------------------------------------------------- what is switched off
> // A group is a place of a part ("3", by its number) or a shape of a design ("n5", by its node).
> // Its members are its faces: of a part by their number in it, of a shape by the patch. Off holds
> // "3" when all of it is off, and "3/12" when that face is.
> export type Off = ReadonlySet<string>;
> export const isOff = (off: Off, group: string, member?: number) =>
>   off.has(group) || (member !== undefined && off.has(`${group}/${member}`));
> export const partlyOff = (off: Off, group: string) => [...off].some((k) => k.startsWith(group + '/'));
> export function switchGroup(off: Off, group: string, on: boolean): Off {
>   const out = new Set([...off].filter((k) => k !== group && !k.startsWith(group + '/')));
>   if (!on) out.add(group);
>   return out;
> }
> export function switchMember(off: Off, group: string, members: number[], member: number, on: boolean): Off {
>   const now = members.filter((m) => (m === member ? !on : isOff(off, group, m)));
>   if (now.length === members.length) return switchGroup(off, group, false);
>   return new Set([...switchGroup(off, group, true), ...now.map((m) => `${group}/${m}`)]);
> }
>
> // The group a face of a result belongs to. More than one when places cannot be told apart.
> export function groupsOf(instances: Instance[]): (p: Patch) => string[] {
>   const byPath = new Map<string, string[]>();
>   const byPart = new Map<number, string[]>();
>   instances.forEach(({ part, path }, i) => {
>     const key = `${part}|${path.split(' / ').join('/')}`;
>     byPath.set(key, [...(byPath.get(key) ?? []), `${i}`]);
>     byPart.set(part, [...(byPart.get(part) ?? []), `${i}`]);
>   });
>   return (p) => {
>     if (p.node !== undefined) return [`n${p.node}`];
>     if (p.part_index === undefined) return [];
>     const alone = byPart.get(p.part_index) ?? [];
>     return byPath.get(`${p.part_index}|${p.path}`) ?? (alone.length === 1 ? alone : []);
>   };
> }
>
> export interface Hidden {
>   faces: Set<number>;   // every patch that is off
>   places: Set<number>;  // those of them whose whole part or shape is off
>   edge: (instance: number, faces: number[]) => boolean;
> }
> export function hidden(off: Off, patches: (Patch | null)[], instances: Instance[]): Hidden {
>   const faces = new Set<number>();
>   const places = new Set<number>();
>   if (off.size) {
>     const groups = groupsOf(instances);
>     patches.forEach((p, i) => {
>       const of = p ? groups(p) : [];
>       if (!p || !of.length) return;
>       if (of.every((g) => isOff(off, g))) places.add(i);
>       if (of.every((g) => isOff(off, g, p.node !== undefined ? i : p.face))) faces.add(i);
>     });
>   }
>   return { faces, places, edge: (instance, of) => off.has(`${instance}`) || (of.length > 0 && of.every((f) => isOff(off, `${instance}`, f))) };
> }
> ```
<!-- context:end -->

## Connections
- [[BOUND_2]] - `contains` [EXTRACTED]
- [[Branch]] - `contains` [EXTRACTED]
- [[CAP]] - `contains` [EXTRACTED]
- [[FaceNumbers]] - `imports` [EXTRACTED]
- [[HUE_GLSL]] - `contains` [EXTRACTED]
- [[Hidden]] - `contains` [EXTRACTED]
- [[INSIDE_2]] - `contains` [EXTRACTED]
- [[Instance_1]] - `imports` [EXTRACTED]
- [[LESS_1]] - `contains` [EXTRACTED]
- [[MORE_1]] - `contains` [EXTRACTED]
- [[OUTSIDE_2]] - `contains` [EXTRACTED]
- [[Off]] - `contains` [EXTRACTED]
- [[PICKED]] - `contains` [EXTRACTED]
- [[PLAIN_3]] - `contains` [EXTRACTED]
- [[Patch_1]] - `imports` [EXTRACTED]
- [[RIGHT]] - `contains` [EXTRACTED]
- [[Rgb]] - `contains` [EXTRACTED]
- [[STATUS_10]] - `contains` [EXTRACTED]
- [[Seam_1]] - `imports` [EXTRACTED]
- [[Vec]] - `imports` [EXTRACTED]
- [[bound()]] - `contains` [EXTRACTED]
- [[css()]] - `contains` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[doc.test.ts]] - `imports_from` [EXTRACTED]
- [[doc.ts]] - `imports_from` [EXTRACTED]
- [[document.tsx]] - `imports_from` [EXTRACTED]
- [[faceLines()]] - `contains` [EXTRACTED]
- [[glsl()]] - `contains` [EXTRACTED]
- [[groupsOf()]] - `contains` [EXTRACTED]
- [[hex()]] - `contains` [EXTRACTED]
- [[hidden()]] - `contains` [EXTRACTED]
- [[hue()]] - `contains` [EXTRACTED]
- [[isOff()]] - `contains` [EXTRACTED]
- [[look.test.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `contains` [EXTRACTED]
- [[niceStep()]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports_from` [EXTRACTED]
- [[partlyOff()]] - `contains` [EXTRACTED]
- [[plane()]] - `contains` [EXTRACTED]
- [[point()_1]] - `contains` [EXTRACTED]
- [[readPoint()]] - `contains` [EXTRACTED]
- [[seamLine()]] - `contains` [EXTRACTED]
- [[sizeLines()]] - `contains` [EXTRACTED]
- [[switchGroup()]] - `contains` [EXTRACTED]
- [[switchMember()]] - `contains` [EXTRACTED]
- [[tree()]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports_from` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270