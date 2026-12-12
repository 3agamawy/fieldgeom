---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# doc.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/src/doc.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts) · 300 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```text
// What the page works out for the document, the three ways to a picture and the checks: texts,
// requests and pixels. Nothing here draws or asks the service, so all of it can be tested.
```

> [!abstract]- Full source (300 lines)
> ```text
> // What the page works out for the document, the three ways to a picture and the checks: texts,
> // requests and pixels. Nothing here draws or asks the service, so all of it can be tested.
> import type { Curvature, DfmAnswer, DirectCamera, DirectCut, FaceRecord, RoundEdit, RoundEntry, ScanReadOut, Unpacked, Vec } from './data.ts';
> import { CAP, PICKED, PLAIN, STATUS, bound, hue, mm } from './look.ts';
> import type { Rgb } from './look.ts';
>
> // Parts of the page that are built and not shown, at the owner's word of 2026-12-11: the loosest
> // seams of a file, the check of the fingerprint, and how the surface bends under a click. The
> // engine and the service answer all three as before, and the code that draws them stays here:
> // true brings one back.
> export const SHOWN = { seams: false as boolean, fingerprintCheck: false as boolean, curvature: false as boolean };
>
> // The three ways to form the surface (docs/specs/PHASE_1_5.md, #8), by the engine's names.
> export type SurfacePath = 'mesh' | 'direct' | 'witnesses';
> export const PATHS: { path: SurfacePath; name: string; what: string }[] = [
>   { path: 'mesh', name: 'triangles', what: 'A surface of triangles made from the field and checked against it.' },
>   { path: 'direct', name: 'direct', what: 'One picture straight from the field: a ray per pixel, made again when the camera rests.' },
>   { path: 'witnesses', name: 'points', what: 'Points on the surface, kept in 3D and filled again only where an edit changed something.' },
> ];
> // The way the page starts with when its link names none: the points (the owner on 2026-12-11,
> // docs/DECISIONS.md, U54). Of the three they are the quickest to a first picture and after an
> // edit, and a little coarser than the triangles. The other two are one press away.
> export const FIRST_PATH: SurfacePath = 'witnesses';
> // The way a link asks for, at the end of the page's address: "#surface=direct". The names of the
> // switch count, and the engine's. What follows "#" stays in the browser, and it outlives the
> // redirect of the start link, which takes the key away.
> export const pathOfAddress = (hash: string): SurfacePath | null => {
>   const asked = new URLSearchParams(hash.replace(/^#/, '')).get('surface');
>   return PATHS.find((p) => p.name === asked || p.path === asked)?.path ?? null;
> };
>
> // ---------------------------------------------------------------------------- stale results
> // A result was made on a state of its model. Once the model has moved on, the result is of the
> // model as it was: it stays on the screen, marked, until it is run again. An undo does not take
> // the mark away: the state number never comes back.
> export const isStale = (madeOn: number | undefined, state: number | undefined): boolean =>
>   madeOn !== undefined && state !== undefined && madeOn !== state;
> export const STALE = 'Made before the last change: run it again.';
>
> // ---------------------------------------------------------------------------- typed numbers
> // One number typed by a person, or null.
> export function readNumber(text: string): number | null {
>   const t = text.trim().replace(',', '.');
>   if (t === '') return null;
>   const n = Number(t);
>   return Number.isFinite(n) ? n : null;
> }
>
> // ---------------------------------------------------------------------------- round features
> const KINDS: Record<string, string> = {
>   hole: 'hole', bore: 'bore', countersink: 'countersink', counterbore: 'counterbore', boss: 'boss',
>   pin: 'pin', spigot: 'spigot', seat: 'seat', cone: 'cone', round_wall: 'round wall',
> };
> // One line for a round feature of an imported part: what it is and where.
> export function roundLine(e: RoundEntry): string {
>   const kind = KINDS[e.kind] ?? e.kind.split('_').join(' ');
>   const size = e.radius_to !== e.radius && e.radius_to > 0
>     ? `⌀${mm(2 * e.radius, 4)} to ⌀${mm(2 * e.radius_to, 4)}` : `⌀${mm(2 * e.radius, 4)}`;
>   const long = Math.hypot(e.to[0] - e.from[0], e.to[1] - e.from[1], e.to[2] - e.from[2]);
>   const depth = e.material ? `${mm(long, 4)} mm high` : e.through ? 'through' : `${mm(long, 4)} mm deep`;
>   return `${kind} ${size}, ${depth}, at ${e.from.map((x) => mm(x, 3)).join(', ')}`;
> }
> // What an edit made of it, in words, and how good that is.
> export type Tone = 'good' | 'warn' | 'bad' | 'dim';
> export function roundNow(e: RoundEntry): { text: string; tone: Tone } {
>   if (e.state !== 'recognized') return { text: `${e.state}: ${e.reason}`, tone: e.state === 'ambiguous' ? 'warn' : 'dim' };
>   const n = e.now;
>   if (!n.edited) return { text: 'as in the file', tone: 'dim' };
>   const moved = n.shift.some((x) => x !== 0);
>   const what = n.removed ? 'removed' : [n.radius !== e.radius && `now ⌀${mm(2 * n.radius, 4)}`,
>     moved && `moved by ${n.shift.map((x) => mm(x, 4)).join(', ')}`].filter(Boolean).join(', ') || 'edited';
>   const tone: Tone = n.state === 'ok' || n.state === 'changed' ? 'good' : n.state === 'ambiguous' ? 'warn' : 'bad';
>   return { text: `${what}: ${n.state}${n.reason ? `, ${n.reason}` : ''}`, tone };
> }
> // Whether it can be edited at all: only what was recognised for sure.
> export const editable = (e: RoundEntry): boolean => e.state === 'recognized';
>
> // The edit a person asked for, or the reason it cannot be asked.
> export function editOf(e: RoundEntry, op: RoundEdit['op'], typed: string): RoundEdit | string {
>   if (!editable(e)) return `It is ${e.state}: ${e.reason}`;
>   const at = { solid: e.solid, index: e.index };
>   if (op === 'remove') return { ...at, op };
>   if (op === 'resize') {
>     const d = readNumber(typed);
>     if (d === null || !(d > 0)) return 'Type the new diameter in mm, above 0.';
>     return { ...at, op, radius: d / 2 };
>   }
>   const parts = typed.trim().split(/[\s,;]+/).filter((p) => p !== '').map((p) => readNumber(p));
>   if (parts.length !== 3 || parts.some((p) => p === null)) return 'Type how far to move it: x y z, in mm.';
>   if (parts.every((p) => p === 0)) return 'That moves it nowhere.';
>   return { ...at, op, by: parts as Vec };
> }
>
> // ---------------------------------------------------------------------------- the 64-bit record
> export function recordLines(r: FaceRecord): string[] {
>   const out = [`Record ${r.record}`, `node ${r.node}, face ${r.face}, placement ${r.placement}` +
>     (r.path.length ? ` (through nodes ${r.path.join(', ')})` : ' (the part itself)')];
>   if (r.feature) out.push(`Owned by ${r.feature.name || r.feature.kind}: ${r.feature.role} ${r.feature.number}`);
>   return out;
> }
>
> // ---------------------------------------------------------------------------- curvature
> // The two radii under a click. A flat direction has no radius.
> export function curvatureLines(c: Curvature): string[] {
>   if (!c.found) return [`Not known: ${c.why}`];
>   const one = (k: number | undefined, r: number | null | undefined) =>
>     r === null || r === undefined || k === 0 ? 'flat' : `${mm(Math.abs(r), 6)} mm ${k! < 0 ? 'hollow' : 'bulging'}`;
>   const how = c.by === 'closed form' ? 'from the formula of the face'
>     : c.by === 'second derivatives' ? 'from the second derivatives of the face, at this point only'
>     : `from ${c.evaluations} evaluations beside this point`;
>   return [`Radii of curvature: ${one(c.k1, c.r1)} and ${one(c.k2, c.r2)}`, `${how}${c.status ? `, ${c.status.split('_').join(' ')}` : ''}`];
> }
>
> // ---------------------------------------------------------------------------- the scan
> // The read-out of a scan against the part: what is proven stands apart from what is only a bound.
> export function readOutLines(s: ScanReadOut): { text: string; tone: Tone }[] {
>   const out: { text: string; tone: Tone }[] = [];
>   const c = s.certified;
>   out.push({
>     tone: 'good',
>     text: c.count === 0 ? 'Certified: no sample'
>       : `Certified: ${c.count} of ${s.samples} samples, from ${mm(c.most_in, 6)} to ${mm(c.most_out, 6)} mm, ` +
>         `${mm(c.mean_size, 6)} mm on average, each within ${bound(c.widest_bound)}`,
>   });
>   if (s.bound_only.count > 0) {
>     out.push({ tone: 'warn', text: `Lower bound only: ${s.bound_only.count} samples, at least ${mm(s.bound_only.at_least, 6)} mm off. Their true distance is not in the numbers above.` });
>   }
>   if (s.unknown > 0) out.push({ tone: 'warn', text: `Not known: ${s.unknown} samples` });
>   const v = s.coverage;
>   out.push({
>     tone: v.flagged > 0 ? 'warn' : 'good',
>     text: `The scan shows ${v.covered} of ${v.points} points of the part (${share(v.covered, v.points)}), ` +
>       `looked for within ${mm(v.reach, 4)} mm` + (v.flagged > 0 ? `. ${v.flagged} ${v.flagged === 1 ? 'face is' : 'faces are'} not seen at all.` : ''),
>   });
>   return out;
> }
> // A share as a percentage. One that is not nothing never shows as 0%, and one that is not all
> // never as 100%.
> export function share(part: number, whole: number): string {
>   if (whole <= 0) return 'none';
>   if (part <= 0) return '0%';
>   if (part >= whole) return '100%';
>   const p = (100 * part) / whole;
>   let digits = 0;
>   while (digits < 6 && (Number(p.toFixed(digits)) >= 100 || Number(p.toFixed(digits)) <= 0)) ++digits;
>   return p.toFixed(digits) + '%';
> }
>
> // ---------------------------------------------------------------------------- checks
> // The answer of a check as lines. `faces`: the numbers the page has for the faces the answer
> // names, in the order the answer names them (the `patch` array of the result).
> export interface DfmLine { text: string; tone: Tone; patch?: number; at?: Vec }
> export function dfmLines(a: DfmAnswer, faces: ArrayLike<number> = []): DfmLine[] {
>   const out: DfmLine[] = [];
>   let next = 0;
>   const take = () => faces[next++] || undefined;
>   if (a.check === 'clearance') {
>     const text = a.relation === 'apart' ? `The two bodies are apart: the gap is proven to be between ${mm(a.least, 6)} and ${mm(a.most, 6)} mm`
>       : a.relation === 'touching' ? `The two bodies touch, or are closer than ${mm(a.most, 6)} mm: 0 cannot be excluded`
>       : a.relation === 'cutting' ? 'The two bodies cut into each other: a point is proven to be inside both'
>       : 'No certified distance was found: nothing is known about the two bodies';
>     out.push({ tone: a.relation === 'apart' ? 'good' : a.relation === 'cutting' ? 'bad' : 'warn', text });
>     if (a.why) out.push({ tone: 'dim', text: a.why });
>   } else if (a.check === 'walls') {
>     const thin = a.thin ?? [];
>     out.push({ tone: thin.length ? 'warn' : 'good', text: thin.length ? `${thin.length} ${thin.length === 1 ? 'wall is' : 'walls are'} thinner than ${mm(a.under, 4)} mm` : `No wall thinner than ${mm(a.under, 4)} mm was found at ${a.points} points` });
>     for (const t of thin) {
>       const patch = take();
>       take();  // the face on the other side
>       out.push({ tone: 'warn', patch, at: t.at, text: `${mm(t.least, 6)} mm thick, within ${bound(t.bound)}, at ${t.at.map((x) => mm(x, 3)).join(', ')} (${t.points} points)` });
>     }
>     if (a.skipped) out.push({ tone: 'dim', text: `${a.skipped} points could not be measured` });
>   } else if (a.check === 'corners') {
>     const corners = a.corners ?? [];
>     const tight = corners.filter((c) => !c.fits);
>     out.push({ tone: tight.length ? 'warn' : 'good', text: tight.length ? `${tight.length} inside ${tight.length === 1 ? 'corner is' : 'corners are'} too tight for a tool of radius ${mm(a.tool_radius, 4)} mm` : `Every inside corner found takes a tool of radius ${mm(a.tool_radius, 4)} mm` });
>     for (const c of corners) {
>       const patch = take();
>       if (c.b !== null) take();
>       if (c.fits) continue;
>       out.push({ tone: 'warn', patch, at: c.at, text: `${c.sharp ? 'sharp edge' : `radius ${mm(c.radius, 6)} mm, from the curvature`}, at ${c.at.map((x) => mm(x, 3)).join(', ')}` });
>     }
>   } else {
>     const faces_ = a.faces ?? [];
>     const hidden = faces_.filter((f) => f.reached < f.points);
>     out.push({ tone: a.unreached ? 'warn' : 'good', text: a.unreached ? `${a.unreached} of ${a.rays} places cannot be reached along this way, on ${hidden.length} ${hidden.length === 1 ? 'face' : 'faces'}` : `All ${a.rays} places can be reached along this way` });
>     for (const f of faces_) {
>       const patch = take();
>       if (f.reached >= f.points) continue;
>       out.push({ tone: f.reached === 0 ? 'bad' : 'warn', patch, text: `a face reached at ${f.reached} of ${f.points} places (${share(f.reached, f.points)})` });
>     }
>   }
>   if (a.note) out.push({ tone: 'dim', text: a.note });
>   return out;
> }
>
> // ---------------------------------------------------------------------------- plan A: a picture
> // The camera of the engine for what the screen shows: an orthographic camera at `position`
> // looking at `target`, with `height` mm from top to bottom, `width` by `rows` pixels.
> export function directCamera(c: { position: number[]; target: number[]; up: number[] }, height: number,
>                              aspect: number, rows: number): DirectCamera {
>   const r = Math.max(1, Math.round(rows));
>   return {
>     eye: c.position.slice(0, 3) as Vec, target: c.target.slice(0, 3) as Vec, up: c.up.slice(0, 3) as Vec,
>     perspective: false, height, width: Math.max(1, Math.round(r * aspect)), rows: r,
>   };
> }
>
> const sub = (a: Vec, b: Vec): Vec => [a[0] - b[0], a[1] - b[1], a[2] - b[2]];
> const cross = (a: Vec, b: Vec): Vec => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
> const dot = (a: Vec, b: Vec) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
> const unit = (a: Vec): Vec => { const n = Math.hypot(...a) || 1; return [a[0] / n, a[1] / n, a[2] / n]; };
> // The frame of a camera: to the right, up and towards the viewer.
> export function frame(c: DirectCamera): { right: Vec; up: Vec; back: Vec } {
>   const back = unit(sub(c.eye, c.target));
>   const right = unit(cross(c.up, back));
>   return { right, up: cross(back, right), back };
> }
>
> // The lamp of the picture, as the triangles are lit (viewport.ts): it stands with the viewer.
> const LAMP = unit([-0.35, 0.55, 0.76]);
> const GLINT = unit([-0.18, 0.29, 0.94]);
> function lit(base: Rgb, n: Vec): Rgb {
>   const light = 0.34 + 0.5 * Math.max(0, dot(n, LAMP)) + 0.18 * Math.max(0, n[2]);
>   const glint = 0.08 * Math.max(0, dot(n, GLINT)) ** 30;
>   return [base[0] * light + glint, base[1] * light + glint, base[2] * light + glint];
> }
>
> // What a pixel of a direct picture says (the `hit` array of the result).
> export const HIT = { none: 0, certified: 1, notProven: 2, open: 3, cut: 4 } as const;
>
> // The page's cut (a point of the plane, and a normal towards the side that is kept) as the engine
> // takes it for a picture of plan A.
> export const directCut = (cut: { point: Vec; normal: Vec } | null): DirectCut | undefined =>
>   cut ? { normal: [0 - cut.normal[0], 0 - cut.normal[1], 0 - cut.normal[2]], offset: 0 - dot(cut.normal, cut.point) } : undefined;
>
> // The picture of plan A as colours, four bytes a pixel, from the top row down. A pixel the ray
> // proved to be on the surface has the colour of its face, lit. One that is not proven is
> // chequered, and one where nothing is known is grey: neither passes for the surface. One on the
> // cut has the colour of cut material.
> export function directImage(r: Unpacked, camera: DirectCamera,
>                             look: { byFace: boolean; picked: ReadonlySet<number>; hidden: ReadonlySet<number> }): Uint8ClampedArray {
>   const { width, rows } = camera;
>   const { right, up, back } = frame(camera);
>   const hit = r.arrays.hit!;
>   const normals = r.arrays.normals!;
>   const patch = r.arrays.patch!;
>   const out = new Uint8ClampedArray(4 * width * rows);
>   const colours = new Map<number, Rgb>();
>   for (let i = 0; i < width * rows; ++i) {
>     const kind = hit[i]!;
>     if (kind === HIT.none) continue;
>     const p = patch[i]!;
>     if (look.hidden.has(p)) continue;
>     let c: Rgb;
>     if (kind === HIT.cut) {
>       c = CAP;
>     } else if (kind === HIT.open) {
>       c = STATUS[2]!;
>     } else {
>       let base = colours.get(p);
>       if (!base) colours.set(p, (base = look.picked.has(p) ? PICKED : look.byFace ? hue(p) : PLAIN));
>       // The normal as the viewer sees it.
>       const w: Vec = [normals[4 * i]! / 127, normals[4 * i + 1]! / 127, normals[4 * i + 2]! / 127];
>       const n: Vec = [dot(w, right), dot(w, up), dot(w, back)];
>       c = lit(base, n[2] < 0 ? [-n[0], -n[1], -n[2]] : n);
>     }
>     if (kind !== HIT.certified && kind !== HIT.cut) {
>       const x = i % width;
>       const y = (i - x) / width;
>       if ((Math.floor(x / 5) + Math.floor(y / 5)) % 2 === 1) c = [c[0] * 0.72, c[1] * 0.72, c[2] * 0.72];
>     }
>     out[4 * i] = 255 * c[0];
>     out[4 * i + 1] = 255 * c[1];
>     out[4 * i + 2] = 255 * c[2];
>     out[4 * i + 3] = 255;
>   }
>   return out;
> }
>
> // One line about a direct picture or about the points, from what the service says of it.
> const seconds = (s: number) => `${s < 10 ? s.toFixed(s < 0.1 ? 3 : 2) : s.toFixed(0)} s`;
> export function directLine(meta: Record<string, unknown>): string {
>   const m = meta as { width: number; rows: number; certified: number; not_proven: number; open: number; on_cut?: number; seconds_cells: number; seconds_rays: number; skipped: number };
>   const cut = m.on_cut ?? 0;
>   const on = m.certified + m.not_proven + m.open + cut;
>   return `${m.width} × ${m.rows} pixels, ${on} on the part` + (cut > 0 ? `, ${cut} of them on the cut` : '') +
>     (m.not_proven + m.open > 0 ? `, ${m.not_proven} not proven, ${m.open} open` : ', all proven') +
>     `, ${m.skipped} rays through empty space only; ${seconds(m.seconds_cells + m.seconds_rays)}`;
> }
> export function pointsLine(meta: Record<string, unknown>): string {
>   const m = meta as { certified: number; bound_only: number; unknown: number; ended?: number; spacing: number; open: number; refilled: boolean; refilled_cells: number; cells: number; made: number; dropped: number; seconds: number };
>   const all = m.certified + m.bound_only + m.unknown;
>   return `${all} points ${mm(m.spacing, 4)} mm apart, ${m.certified} certified` +
>     (m.ended ? `, ${m.ended} end at an edge of their face` : '') +
>     (m.bound_only + m.unknown > 0 ? `, ${m.bound_only} bound only, ${m.unknown} unknown` : '') +
>     (m.open > 0 ? `, ${m.open} cells left open` : '') +
>     (m.refilled ? `; after the change ${m.refilled_cells} of ${m.cells} cells were filled again (${m.made} points made, ${m.dropped} dropped)` : '') +
>     `; ${seconds(m.seconds)}`;
> }
> ```
<!-- context:end -->

## Connections
- [[BOUND_2]] - `imports` [EXTRACTED]
- [[CAP]] - `imports` [EXTRACTED]
- [[Curvature_1]] - `imports` [EXTRACTED]
- [[DfmAnswer]] - `imports` [EXTRACTED]
- [[DfmLine]] - `contains` [EXTRACTED]
- [[DirectCamera]] - `imports` [EXTRACTED]
- [[DirectCut]] - `imports` [EXTRACTED]
- [[FIRST_PATH]] - `contains` [EXTRACTED]
- [[FaceRecord]] - `imports` [EXTRACTED]
- [[GLINT]] - `contains` [EXTRACTED]
- [[HIT_5]] - `contains` [EXTRACTED]
- [[KINDS]] - `contains` [EXTRACTED]
- [[LAMP]] - `contains` [EXTRACTED]
- [[PATHS]] - `contains` [EXTRACTED]
- [[PICKED]] - `imports` [EXTRACTED]
- [[PLAIN_3]] - `imports` [EXTRACTED]
- [[Rgb]] - `imports` [EXTRACTED]
- [[RoundEdit_1]] - `imports` [EXTRACTED]
- [[RoundEntry_1]] - `imports` [EXTRACTED]
- [[SHOWN_6]] - `contains` [EXTRACTED]
- [[STALE]] - `contains` [EXTRACTED]
- [[STATUS_10]] - `imports` [EXTRACTED]
- [[ScanReadOut]] - `imports` [EXTRACTED]
- [[SurfacePath_1]] - `contains` [EXTRACTED]
- [[Tone]] - `contains` [EXTRACTED]
- [[Unpacked_1]] - `imports` [EXTRACTED]
- [[Vec]] - `imports` [EXTRACTED]
- [[bound()]] - `imports` [EXTRACTED]
- [[cross()_5]] - `contains` [EXTRACTED]
- [[curvatureLines()]] - `contains` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[dfmLines()]] - `contains` [EXTRACTED]
- [[directCamera()]] - `contains` [EXTRACTED]
- [[directCut()]] - `contains` [EXTRACTED]
- [[directImage()]] - `contains` [EXTRACTED]
- [[directLine()]] - `contains` [EXTRACTED]
- [[doc.test.ts]] - `imports_from` [EXTRACTED]
- [[document.tsx]] - `imports_from` [EXTRACTED]
- [[dot()_6]] - `contains` [EXTRACTED]
- [[editOf()]] - `contains` [EXTRACTED]
- [[editable()]] - `contains` [EXTRACTED]
- [[frame()_1]] - `contains` [EXTRACTED]
- [[hue()]] - `imports` [EXTRACTED]
- [[isStale()]] - `contains` [EXTRACTED]
- [[lit()]] - `contains` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `imports` [EXTRACTED]
- [[panels.tsx]] - `imports_from` [EXTRACTED]
- [[pathOfAddress()]] - `contains` [EXTRACTED]
- [[pointsLine()]] - `contains` [EXTRACTED]
- [[readNumber()]] - `contains` [EXTRACTED]
- [[readOutLines()]] - `contains` [EXTRACTED]
- [[recordLines()]] - `contains` [EXTRACTED]
- [[roundLine()]] - `contains` [EXTRACTED]
- [[roundNow()]] - `contains` [EXTRACTED]
- [[seconds()_1]] - `contains` [EXTRACTED]
- [[share()]] - `contains` [EXTRACTED]
- [[sub()]] - `contains` [EXTRACTED]
- [[unit()_12]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports_from` [EXTRACTED]
- [[workspace.tsx]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74