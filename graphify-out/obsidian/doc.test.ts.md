---
source_file: "apps/web/test/doc.test.ts"
type: "code"
community: "Community 74"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# doc.test.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/test/doc.test.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/doc.test.ts) · 266 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```text
// The page's own work for Phase 1.5 (docs/specs/PHASE_1_5.md, marks 106, 111, 134, 138 to 141):
// stale marks, the texts of the document and the checks, and the pixels of a direct picture.
```

> [!abstract]- Full source (266 lines)
> ```text
> // The page's own work for Phase 1.5 (docs/specs/PHASE_1_5.md, marks 106, 111, 134, 138 to 141):
> // stale marks, the texts of the document and the checks, and the pixels of a direct picture.
> import assert from 'node:assert/strict';
> import { test } from 'node:test';
>
> import type { Curvature, DfmAnswer, RoundEntry, ScanReadOut, Unpacked } from '../src/data.ts';
> import { FIRST_PATH, HIT, PATHS, SHOWN, curvatureLines, dfmLines, directCamera, directCut, directImage, directLine, editOf, editable, frame, isStale, pathOfAddress, pointsLine, readNumber, readOutLines, recordLines, roundLine, roundNow, share } from '../src/doc.ts';
> import { PICKED, STATUS } from '../src/look.ts';
>
> test('a result is stale once its model has moved on, and an undo does not clear the mark', () => {
>   assert.equal(isStale(3, 3), false);
>   assert.equal(isStale(3, 4), true);
>   // Edit (4), then undo (5): the geometry is that of state 3 again, the number is not.
>   assert.equal(isStale(3, 5), true);
>   // Run again on 5: current.
>   assert.equal(isStale(5, 5), false);
>   // Nothing is known yet: nothing is marked.
>   assert.equal(isStale(undefined, 4), false);
>   assert.equal(isStale(4, undefined), false);
> });
>
> test('the three ways to a picture are all offered', () => {
>   assert.deepEqual(PATHS.map((p) => p.path), ['mesh', 'direct', 'witnesses']);
>   assert.equal(new Set(PATHS.map((p) => p.name)).size, 3);
> });
>
> test('the page starts with the points when its link names no way', () => {
>   assert.equal(FIRST_PATH, 'witnesses');
>   assert.equal(PATHS.find((p) => p.path === FIRST_PATH)?.name, 'points');
> });
>
> test('a link names the way to a picture after "#"', () => {
>   assert.equal(pathOfAddress('#surface=triangles'), 'mesh');
>   assert.equal(pathOfAddress('#surface=direct'), 'direct');
>   assert.equal(pathOfAddress('#surface=points'), 'witnesses');
>   // The engine's names count too.
>   assert.equal(pathOfAddress('#surface=mesh'), 'mesh');
>   assert.equal(pathOfAddress('#surface=witnesses'), 'witnesses');
>   // Nothing asked, or something that is not offered: the page keeps its own start.
>   assert.equal(pathOfAddress(''), null);
>   assert.equal(pathOfAddress('#'), null);
>   assert.equal(pathOfAddress('#surface=voxels'), null);
>   assert.equal(pathOfAddress('#other=1&surface=points'), 'witnesses');
> });
>
> test('a typed number is a number or nothing', () => {
>   assert.equal(readNumber(' 4.5 '), 4.5);
>   assert.equal(readNumber('4,5'), 4.5);
>   assert.equal(readNumber('-2e-3'), -0.002);
>   assert.equal(readNumber(''), null);
>   assert.equal(readNumber('four'), null);
>   assert.equal(readNumber('1/0'), null);
> });
>
> const hole: RoundEntry = {
>   solid: 0, index: 2, kind: 'hole', state: 'recognized', reason: '', material: false, through: true,
>   from: [12, 12, 0], to: [12, 12, 10], radius: 3, radius_to: 3, faces: [7], of: null,
>   now: { state: 'ok', reason: '', edited: false, removed: false, radius: 3, shift: [0, 0, 0], touched: [] },
> };
>
> test('a round feature reads as what it is, where, and what an edit made of it', () => {
>   assert.equal(roundLine(hole), 'hole ⌀6, through, at 12, 12, 0');
>   assert.equal(roundLine({ ...hole, through: false, to: [12, 12, 6] }), 'hole ⌀6, 6 mm deep, at 12, 12, 0');
>   assert.equal(roundLine({ ...hole, kind: 'boss', material: true, through: false, to: [12, 12, 4] }), 'boss ⌀6, 4 mm high, at 12, 12, 0');
>   assert.equal(roundLine({ ...hole, kind: 'countersink', radius_to: 5, through: false, to: [12, 12, 2.5] }), 'countersink ⌀6 to ⌀10, 2.5 mm deep, at 12, 12, 0');
>   assert.equal(roundLine({ ...hole, kind: 'round_wall' }).startsWith('round wall '), true);
>
>   assert.deepEqual(roundNow(hole), { text: 'as in the file', tone: 'dim' });
>   assert.deepEqual(roundNow({ ...hole, now: { ...hole.now, edited: true, radius: 4.5, state: 'changed', reason: 'it reaches face 3' } }),
>     { text: 'now ⌀9: changed, it reaches face 3', tone: 'good' });
>   assert.deepEqual(roundNow({ ...hole, now: { ...hole.now, edited: true, shift: [3, 2, 0] } }), { text: 'moved by 3, 2, 0: ok', tone: 'good' });
>   assert.deepEqual(roundNow({ ...hole, now: { ...hole.now, edited: true, removed: true } }), { text: 'removed: ok', tone: 'good' });
>   assert.equal(roundNow({ ...hole, now: { ...hole.now, edited: true, radius: 40, state: 'broken', reason: 'it leaves the part' } }).tone, 'bad');
>   assert.equal(roundNow({ ...hole, now: { ...hole.now, edited: true, radius: 20, state: 'ambiguous', reason: 'near the boundary' } }).tone, 'warn');
>   // What was not recognised for sure says why, and is not offered for editing.
>   const unsure: RoundEntry = { ...hole, state: 'ambiguous', reason: 'another hole crosses it' };
>   assert.deepEqual(roundNow(unsure), { text: 'ambiguous: another hole crosses it', tone: 'warn' });
>   assert.equal(editable(unsure), false);
>   assert.equal(editable({ ...hole, state: 'unsupported' }), false);
>   assert.equal(editable(hole), true);
> });
>
> test('an edit is asked as the service takes it, or refused with the reason', () => {
>   // A person types a diameter: the engine is asked for a radius.
>   assert.deepEqual(editOf(hole, 'resize', '9'), { solid: 0, index: 2, op: 'resize', radius: 4.5 });
>   assert.deepEqual(editOf(hole, 'move', '3, 2 0'), { solid: 0, index: 2, op: 'move', by: [3, 2, 0] });
>   assert.deepEqual(editOf(hole, 'remove', ''), { solid: 0, index: 2, op: 'remove' });
>   for (const [op, typed] of [['resize', ''], ['resize', '0'], ['resize', '-4'], ['resize', 'big'], ['move', '1 2'], ['move', '0 0 0'], ['move', 'a b c']] as const) {
>     assert.equal(typeof editOf(hole, op, typed), 'string', `${op} "${typed}"`);
>   }
>   assert.equal(typeof editOf({ ...hole, state: 'ambiguous', reason: 'crossed' }, 'remove', ''), 'string');
> });
>
> test('the record of a face shows all its parts', () => {
>   assert.deepEqual(recordLines({ record: '0100000200000003', node: 2, face: 1, placement: 3, path: [9, 4], feature: null }),
>     ['Record 0100000200000003', 'node 2, face 1, placement 3 (through nodes 9, 4)']);
>   const owned = recordLines({ record: '0100000200000000', node: 2, face: 1, placement: 0, path: [], feature: { id: 2, name: 'H1', kind: 'hole', role: 'wall', number: 0 } });
>   assert.deepEqual(owned.slice(1), ['node 2, face 1, placement 0 (the part itself)', 'Owned by H1: wall 0']);
> });
>
> test('the two radii under a click, and where there are none', () => {
>   const wall: Curvature = { found: true, by: 'closed form', why: '', k1: 0, k2: -1 / 3, r1: null, r2: -3, status: 'certified', evaluations: 1 };
>   assert.deepEqual(curvatureLines(wall), ['Radii of curvature: flat and 3 mm hollow', 'from the formula of the face, certified']);
>   const ball: Curvature = { found: true, by: 'second derivatives', why: '', k1: 0.1, k2: 0.1, r1: 10, r2: 10, status: 'bound_only', evaluations: 1 };
>   assert.deepEqual(curvatureLines(ball), ['Radii of curvature: 10 mm bulging and 10 mm bulging', 'from the second derivatives of the face, at this point only, bound only']);
>   assert.equal(curvatureLines({ ...ball, by: 'differences', evaluations: 4 })[1], 'from 4 evaluations beside this point, bound only');
>   assert.deepEqual(curvatureLines({ found: false, by: 'none', why: 'two faces meet here', evaluations: 0 }), ['Not known: two faces meet here']);
> });
>
> const scan: ScanReadOut = {
>   samples: 1000,
>   certified: { count: 900, most_out: 0.1, most_in: -0.02, mean_size: 0.01, widest_bound: 1e-9, worst: 17 },
>   bound_only: { count: 80, at_least: 0.4, farthest: 3 },
>   unknown: 20,
>   coverage: { note: '', spacing: 0.5, reach: 0.25, points: 5000, covered: 4000, flagged: 2, faces: [] },
> };
>
> test('a scan is read out with what is proven apart from what is only a bound', () => {
>   const lines = readOutLines(scan);
>   assert.equal(lines.length, 4);
>   assert.deepEqual(lines[0], { tone: 'good', text: 'Certified: 900 of 1000 samples, from -0.02 to 0.1 mm, 0.01 mm on average, each within 1.0e-9 mm' });
>   // The bound-only samples have a line of their own, and say that they are not in the numbers above.
>   assert.equal(lines[1]!.tone, 'warn');
>   assert.match(lines[1]!.text, /^Lower bound only: 80 samples, at least 0\.4 mm off\./);
>   assert.match(lines[1]!.text, /not in the numbers above/);
>   assert.deepEqual(lines[2], { tone: 'warn', text: 'Not known: 20 samples' });
>   assert.equal(lines[3]!.tone, 'warn');
>   assert.match(lines[3]!.text, /shows 4000 of 5000 points of the part \(80%\).*2 faces are not seen at all/);
>   // A scan that is all certified and sees everything has two good lines and no other.
>   const clean = readOutLines({ ...scan, certified: { ...scan.certified, count: 1000 }, bound_only: { count: 0, at_least: 0, farthest: null }, unknown: 0,
>     coverage: { ...scan.coverage, covered: 5000, flagged: 0 } });
>   assert.deepEqual(clean.map((l) => l.tone), ['good', 'good']);
>   assert.equal(readOutLines({ ...scan, certified: { ...scan.certified, count: 0 } })[0]!.text, 'Certified: no sample');
> });
>
> test('a share that is not nothing never shows as 0%, and one that is not all never as 100%', () => {
>   assert.equal(share(0, 10), '0%');
>   assert.equal(share(10, 10), '100%');
>   assert.equal(share(1, 4), '25%');
>   assert.equal(share(1, 100000), '0.001%');
>   assert.equal(share(99999, 100000), '99.999%');
>   assert.equal(share(3, 0), 'none');
> });
>
> test('the answer of every check is put in words, with the faces it names', () => {
>   const walls: DfmAnswer = { check: 'walls', note: '', spacing: 0.5, under: 4.5, points: 900, skipped: 3,
>     thin: [{ face: 'a', opposite: 'b', least: 4, bound: 1e-9, status: 'certified', at: [48, 12, 0], points: 31 }] };
>   const w = dfmLines(walls, [5, 9]);
>   assert.equal(w[0]!.text, '1 wall is thinner than 4.5 mm');
>   assert.equal(w[0]!.tone, 'warn');
>   assert.deepEqual(w[1], { tone: 'warn', patch: 5, at: [48, 12, 0], text: '4 mm thick, within 1.0e-9 mm, at 48, 12, 0 (31 points)' });
>   assert.equal(w[2]!.text, '3 points could not be measured');
>   assert.equal(dfmLines({ ...walls, thin: [], skipped: 0 })[0]!.tone, 'good');
>
>   const corners: DfmAnswer = { check: 'corners', note: '', spacing: 0.5, tool_radius: 4, refused: 1, corners: [
>     { sharp: false, radius: 3, status: 'from_curvature', fits: false, a: 'a', b: null, at: [1, 2, 3], points: 8 },
>     { sharp: false, radius: 6, status: 'from_curvature', fits: true, a: 'c', b: null, at: [4, 5, 6], points: 8 },
>     { sharp: true, radius: 0, status: 'edge', fits: false, a: 'd', b: 'e', at: [7, 8, 9], points: 8 }] };
>   const c = dfmLines(corners, [11, 12, 13, 14]);
>   assert.equal(c[0]!.text, '2 inside corners are too tight for a tool of radius 4 mm');
>   // The corner that fits is not listed, and the faces stay in step: one, one, then two.
>   assert.deepEqual(c.slice(1).map((l) => [l.patch, l.text]), [[11, 'radius 3 mm, from the curvature, at 1, 2, 3'], [13, 'sharp edge, at 7, 8, 9']]);
>
>   const reach: DfmAnswer = { check: 'reach', note: 'a note', spacing: 0.5, rays: 400, unreached: 50, faces: [
>     { face: 'a', points: 100, reached: 100, share: 1, status: 'counted' }, { face: 'b', points: 50, reached: 0, share: 0, status: 'counted' }] };
>   const r = dfmLines(reach, [3, 4]);
>   assert.equal(r[0]!.text, '50 of 400 places cannot be reached along this way, on 1 face');
>   assert.deepEqual(r[1], { tone: 'bad', patch: 4, text: 'a face reached at 0 of 50 places (0%)' });
>   assert.deepEqual(r[2], { tone: 'dim', text: 'a note' });
>
>   const gap = (relation: string, status: string): DfmAnswer => ({ check: 'clearance', note: '', spacing: 0, relation, status, least: 2, most: 2.005, reached: true, why: '' });
>   assert.deepEqual(dfmLines(gap('apart', 'certified'))[0], { tone: 'good', text: 'The two bodies are apart: the gap is proven to be between 2 and 2.005 mm' });
>   // Touching is a bound and the word for it, never a certified number.
>   assert.equal(dfmLines(gap('touching', 'bound_only'))[0]!.tone, 'warn');
>   assert.match(dfmLines(gap('touching', 'bound_only'))[0]!.text, /0 cannot be excluded/);
>   assert.equal(dfmLines(gap('cutting', 'certified'))[0]!.tone, 'bad');
>   assert.equal(dfmLines(gap('unknown', 'unknown'))[0]!.tone, 'warn');
> });
>
> test('the camera of a direct picture is the one on the screen', () => {
>   const c = directCamera({ position: [10, 0, 0], target: [0, 0, 0], up: [0, 0, 1] }, 40, 16 / 9, 90.4);
>   assert.deepEqual(c, { eye: [10, 0, 0], target: [0, 0, 0], up: [0, 0, 1], perspective: false, height: 40, width: 160, rows: 90 });
>   const f = frame(c);
>   // Looking along −x with z up: right is +y, and the viewer is at +x.
>   assert.deepEqual(f.back, [1, 0, 0]);
>   assert.deepEqual(f.right.map((x) => Math.round(x)), [0, 1, 0]);
>   assert.deepEqual(f.up.map((x) => Math.round(x)), [0, 0, 1]);
> });
>
> test('a direct picture shows only proven pixels as the surface', () => {
>   const camera = directCamera({ position: [10, 0, 0], target: [0, 0, 0], up: [0, 0, 1] }, 4, 1, 12);
>   const n = camera.width * camera.rows;
>   const hit = new Uint8Array(n);
>   const normals = new Int8Array(4 * n);
>   const patch = new Uint32Array(n);
>   // Six pixels in the top row: nothing, certified, not proven, open, a picked face, a hidden face.
>   hit.set([HIT.none, HIT.certified, HIT.notProven, HIT.open, HIT.certified, HIT.certified]);
>   patch.set([0, 7, 7, 0, 8, 9]);
>   for (let i = 0; i < n; ++i) normals[4 * i] = 127;  // facing the viewer
>   const r = { meta: {}, arrays: { hit, normals, patch, t: new Float32Array(n), within: new Float32Array(n) } } as unknown as Unpacked;
>   const image = directImage(r, camera, { byFace: true, picked: new Set([8]), hidden: new Set([9]) });
>   const pixel = (i: number) => [...image.subarray(4 * i, 4 * i + 4)];
>   assert.deepEqual(pixel(0), [0, 0, 0, 0]);  // nothing there: see-through
>   assert.equal(pixel(1)[3], 255);
>   // The same face, not proven: not the colour of the proven pixel beside it once the chequer is on.
>   const plain = directImage(r, camera, { byFace: false, picked: new Set(), hidden: new Set() });
>   const dark = new Uint8Array(n);
>   dark.fill(HIT.notProven);
>   const chequered = directImage({ ...r, arrays: { ...r.arrays, hit: dark } } as unknown as Unpacked, camera, { byFace: false, picked: new Set(), hidden: new Set() });
>   const colours = new Set<string>();
>   for (let i = 0; i < n; ++i) colours.add(chequered.subarray(4 * i, 4 * i + 3).join(','));
>   assert.equal(colours.size, 2, 'a region that is not proven is chequered');
>   assert.equal(colours.has(plain.subarray(4, 7).join(',')), true, 'its light squares have the colour of the face');
>   // Open: the grey of "unknown", never a face colour.
>   const grey = STATUS[2]!.map((x) => Math.round(255 * x));
>   assert.deepEqual(pixel(3).slice(0, 3).map((x, k) => Math.abs(x - grey[k]!) <= 1), [true, true, true]);
>   // The picked face is lit in the colour of a choice: brightest in red, as that colour is.
>   const picked = pixel(4);
>   assert.equal(picked[0]! > picked[2]!, PICKED[0] > PICKED[2]);
>   assert.notDeepEqual(picked, pixel(1));
>   assert.deepEqual(pixel(5), [0, 0, 0, 0]);  // hidden: left out
>   // A face turned away from the lamp is darker than one that faces it.
>   const turned = new Int8Array(normals);
>   turned[4] = 0; turned[5] = -127;
>   const side = directImage({ ...r, arrays: { ...r.arrays, normals: turned } } as unknown as Unpacked, camera, { byFace: false, picked: new Set(), hidden: new Set() });
>   assert.equal(side[4]! < plain[4]!, true);
> });
>
> test('the cut of the page goes to the engine the other way round, and a pixel on the cut has its own colour', () => {
>   // The page keeps the side its normal points to. The engine keeps dot(normal, x) <= offset.
>   assert.deepEqual(directCut({ point: [14.25, 0, 0], normal: [1, 0, 0] }), { normal: [-1, 0, 0], offset: -14.25 });
>   assert.deepEqual(directCut({ point: [0, 0, 3], normal: [0, 0, -1] }), { normal: [0, 0, 1], offset: 3 });
>   assert.equal(directCut(null), undefined);
>   const camera = directCamera({ position: [10, 0, 0], target: [0, 0, 0], up: [0, 0, 1] }, 4, 1, 12);
>   const n = camera.width * camera.rows;
>   const hit = new Uint8Array(n);
>   hit.fill(HIT.cut);
>   hit[0] = HIT.certified;
>   const normals = new Int8Array(4 * n);
>   for (let i = 0; i < n; ++i) normals[4 * i] = 127;
>   const r = { meta: {}, arrays: { hit, normals, patch: new Uint32Array(n), t: new Float32Array(n), within: new Float32Array(n) } } as unknown as Unpacked;
>   const image = directImage(r, camera, { byFace: false, picked: new Set(), hidden: new Set() });
>   // Every pixel on the cut has the same colour, with no chequer, and it is not the surface's.
>   const colours = new Set<string>();
>   for (let i = 1; i < n; ++i) colours.add(image.subarray(4 * i, 4 * i + 4).join(','));
>   assert.equal(colours.size, 1);
>   assert.notEqual([...colours][0], image.subarray(0, 4).join(','));
>   assert.match(directLine({ width: 8, rows: 6, certified: 10, not_proven: 0, open: 0, on_cut: 7, skipped: 3, seconds_cells: 0, seconds_rays: 0.004 }),
>     /17 on the part, 7 of them on the cut, all proven/);
>   assert.match(pointsLine({ certified: 900, bound_only: 0, unknown: 0, ended: 120, spacing: 0.5, open: 0, refilled: false, refilled_cells: 0, cells: 800, made: 0, dropped: 0, seconds: 0.5 }),
>     /900 certified, 120 end at an edge of their face; 0\.50 s/);
> });
>
> test('three parts of the page are built and not shown', () => {
>   assert.deepEqual(SHOWN, { seams: false, fingerprintCheck: false, curvature: false });
> });
>
> test('the lines about a picture and about the points say what was proven and how long it took', () => {
>   assert.equal(directLine({ width: 640, rows: 480, certified: 1000, not_proven: 0, open: 0, skipped: 300000, seconds_cells: 0.01, seconds_rays: 0.24 }),
>     '640 × 480 pixels, 1000 on the part, all proven, 300000 rays through empty space only; 0.25 s');
>   assert.match(directLine({ width: 8, rows: 6, certified: 10, not_proven: 2, open: 1, skipped: 0, seconds_cells: 0, seconds_rays: 0.004 }), /13 on the part, 2 not proven, 1 open/);
>   assert.equal(pointsLine({ certified: 900, bound_only: 0, unknown: 0, spacing: 0.5, open: 0, refilled: false, refilled_cells: 0, cells: 800, made: 0, dropped: 0, seconds: 0.5 }),
>     '900 points 0.5 mm apart, 900 certified; 0.50 s');
>   assert.match(pointsLine({ certified: 900, bound_only: 5, unknown: 1, spacing: 0.5, open: 2, refilled: true, refilled_cells: 40, cells: 800, made: 44, dropped: 41, seconds: 0.02 }),
>     /906 points.*5 bound only, 1 unknown, 2 cells left open; after the change 40 of 800 cells were filled again \(44 points made, 41 dropped\); 0\.020 s/);
> });
> ```
<!-- context:end -->

## Connections
- [[Curvature_1]] - `imports` [EXTRACTED]
- [[DfmAnswer]] - `imports` [EXTRACTED]
- [[FIRST_PATH]] - `imports` [EXTRACTED]
- [[HIT_5]] - `imports` [EXTRACTED]
- [[PATHS]] - `imports` [EXTRACTED]
- [[PICKED]] - `imports` [EXTRACTED]
- [[RoundEntry_1]] - `imports` [EXTRACTED]
- [[SHOWN_6]] - `imports` [EXTRACTED]
- [[STATUS_10]] - `imports` [EXTRACTED]
- [[ScanReadOut]] - `imports` [EXTRACTED]
- [[Unpacked_1]] - `imports` [EXTRACTED]
- [[curvatureLines()]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[dfmLines()]] - `imports` [EXTRACTED]
- [[directCamera()]] - `imports` [EXTRACTED]
- [[directCut()]] - `imports` [EXTRACTED]
- [[directImage()]] - `imports` [EXTRACTED]
- [[directLine()]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports_from` [EXTRACTED]
- [[editOf()]] - `imports` [EXTRACTED]
- [[editable()]] - `imports` [EXTRACTED]
- [[frame()_1]] - `imports` [EXTRACTED]
- [[hole_3]] - `contains` [EXTRACTED]
- [[isStale()]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[pathOfAddress()]] - `imports` [EXTRACTED]
- [[pointsLine()]] - `imports` [EXTRACTED]
- [[readNumber()]] - `imports` [EXTRACTED]
- [[readOutLines()]] - `imports` [EXTRACTED]
- [[recordLines()]] - `imports` [EXTRACTED]
- [[ref_node_assert]] - `imports_from` [EXTRACTED]
- [[ref_node_test]] - `imports_from` [EXTRACTED]
- [[roundLine()]] - `imports` [EXTRACTED]
- [[roundNow()]] - `imports` [EXTRACTED]
- [[scan_2]] - `contains` [EXTRACTED]
- [[share()]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74