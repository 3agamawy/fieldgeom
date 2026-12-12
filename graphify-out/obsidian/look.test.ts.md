---
source_file: "apps/web/test/look.test.ts"
type: "code"
community: "Community 252"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# look.test.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/test/look.test.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/look.test.ts) · 176 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `26946cb1b` · viewer: parts and faces can be switched off and on in the picture
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

> [!abstract]- Full source (176 lines)
> ```text
> import assert from 'node:assert/strict';
> import { test } from 'node:test';
>
> import { unpack } from '../src/data.ts';
> import { bound, faceLines, hidden, hue, isOff, mm, niceStep, partlyOff, plane, point, readPoint, seamLine, sizeLines, switchGroup, switchMember, tree } from '../src/look.ts';
> import type { Off } from '../src/look.ts';
> import type { FaceNumbers } from '../src/data.ts';
>
> test('a pack comes apart as apps/service/pack.h puts it together', () => {
>   let header = JSON.stringify({
>     meta: { note: 'é' },
>     arrays: { value: { type: 'f64', offset: 0, count: 2 }, status: { type: 'u8', offset: 16, count: 3 } },
>   });
>   let head = new TextEncoder().encode(header);
>   while (head.length % 8) head = new TextEncoder().encode((header += ' '));
>   const bytes = new ArrayBuffer(8 + head.length + 24);
>   new Uint8Array(bytes).set([70, 71, 66, 49]);
>   new DataView(bytes).setUint32(4, head.length, true);
>   new Uint8Array(bytes).set(head, 8);
>   new Float64Array(bytes, 8 + head.length, 2).set([0.1, -5]);
>   new Uint8Array(bytes, 8 + head.length + 16, 3).set([2, 1, 0]);
>   const got = unpack(bytes);
>   assert.equal(got.meta.note, 'é');
>   assert.deepEqual([...got.arrays.value!], [0.1, -5]);
>   assert.deepEqual([...got.arrays.status!], [2, 1, 0]);
>   assert.throws(() => unpack(new ArrayBuffer(16)));
> });
>
> test('numbers read and write as a person expects', () => {
>   assert.equal(mm(12.7), '12.7');
>   assert.equal(mm(3e-9), '3.0e-9');
>   assert.equal(mm(0), '0');
>   assert.equal(mm(null), 'none');
>   assert.equal(bound(1.44e-12), '1.5e-12 mm');
>   assert.equal(bound(0.0012), '0.0012 mm');
>   assert.equal(bound(0), '0 mm');
>   assert.equal(bound(null), 'none');
>   for (let i = 0; i < 2000; ++i) {
>     const v = 10 ** (-15 + 0.009 * i) * (1 + 1e-9);
>     assert.ok(parseFloat(bound(v)) >= v && parseFloat(bound(v)) <= 1.11 * v, String(v));
>   }
>   assert.equal(point([1, -2e-15, 12.7000000001]), '1,  0,  12.7');
>   assert.deepEqual(readPoint(' 1, 2.5 ; -3e1 '), [1, 2.5, -30]);
>   assert.equal(readPoint('1 2'), null);
>   assert.equal(readPoint('1 2 x'), null);
>   assert.equal(readPoint(''), null);
>   assert.deepEqual([0.013, 4, 8].map(niceStep), [0.01, 5, 10]);
> });
>
> test('a cut covers the part, with its axes in order', () => {
>   const p = plane(2, 5, [[0, 0, 0], [40, 30.5, 12.7]], 401);
>   assert.deepEqual([p.u, p.v], [[1, 0, 0], [0, 1, 0]]);
>   assert.deepEqual(p.origin, [20, 15.25, 5]);
>   assert.equal(p.width, 52);
>   assert.equal(p.nx, 401);
>   assert.ok(p.ny < p.nx && p.ny > 100);
> });
>
> test('places become a tree, and two with one name stay two', () => {
>   const at = (path: string) => ({ part: 0, path, matrix: [] });
>   const t = tree([at('a / pin'), at('a / pin'), at('b / c / nut'), at('plate')]);
>   assert.deepEqual(t.branches.map((b) => b.name), ['a', 'b']);
>   assert.deepEqual(t.branches[0]!.places.map((p) => p.instance), [0, 1]);
>   assert.equal(t.branches[1]!.branches[0]!.places[0]!.name, 'nut');
>   assert.equal(t.places[0]!.instance, 3);
> });
>
> test('neighbouring faces get colours that are far apart', () => {
>   for (let n = 1; n < 200; ++n) {
>     const [a, b] = [hue(n), hue(n + 1)];
>     assert.ok(Math.hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]) > 0.2);
>     assert.ok(a.every((x) => x >= 0 && x <= 1));
>   }
> });
>
> test('a seam says its edge, its faces and its gap, never rounded to nothing', () => {
>   assert.equal(seamLine({ part: 0, edge: 12, faces: [3, 4], gap: 0.01 }), 'edge #12 between faces #3 and #4: 0.01 mm');
>   assert.equal(seamLine({ part: 0, edge: 7, faces: [9], gap: 2.5e-7 }), 'edge #7 of face #9: 0.00000025 mm');
>   assert.equal(seamLine({ part: 1, edge: 7, faces: [], gap: 3e-12 }, 'pin'), 'pin: edge #7: 3.0e-12 mm');
> });
>
> test('a picked face says its numbers as the file gives them', () => {
>   const edges = [
>     { id: 20, kind: 'circle', radius: 7.5, diameter: 15, length: 47.12388980384689 },
>     { id: 21, kind: 'line', length: 22 },
>     { id: 22, kind: 'b_spline', length: 3.25, measured_within: 1e-4 },
>   ];
>   const neighbours = [{ id: 30, surface: 'plane' }, { id: 31, surface: 'plane' }];
>   const base = { id: 12, name: '', part: 'cylinder', path: '', placed: false, edges, neighbours };
>   const cylinder = faceLines({ ...base, surface: { kind: 'cylinder', axis: { point: [5, -3, 2], direction: [0, 0, 1] }, radius: 7.5, diameter: 15 } });
>   assert.deepEqual(cylinder, [
>     'Cylinder, radius 7.5 mm, diameter 15 mm',
>     'Axis through 5,  -3,  2 along 0,  0,  1',
>     'Edges: circle #20 radius 7.5 mm (47.12389 mm long), line #21 22 mm long, b_spline #22 about 3.25 mm long',
>     'Next to faces #30 (plane), #31 (plane)',
>   ]);
>   const cone = faceLines({ ...base, edges: [], neighbours: [], surface: {
>     kind: 'cone', axis: { point: [0, 0, 0], direction: [0, 0, 1] }, half_angle: 0.3217505543966422,
>     half_angle_degrees: 18.43494882292201, radius_at_axis_point: 6, apex: [0, 0, -18], radii_at_ends: [6, 11] } });
>   assert.equal(cone[0], 'Cone, half angle 18.434949°, radii 6 mm and 11 mm at its ends');
>   assert.equal(cone[1], 'Axis through 0,  0,  0 along 0,  0,  1, apex at 0,  0,  -18');
>   const plane = faceLines({ ...base, edges: [], neighbours: [], surface: { kind: 'plane', point: [0, 0, 12.7], normal: [0, 0, 1] } });
>   assert.deepEqual(plane, ['Plane through 0,  0,  12.7, facing 0,  0,  1']);
>   const torus = faceLines({ ...base, edges: [], neighbours: [], surface: { kind: 'torus', axis: { point: [0, 0, 5], direction: [0, 0, 1] }, major_radius: 20, minor_radius: 6 } });
>   assert.equal(torus[0], 'Torus, radii 20 mm and 6 mm');
>   const sphere = faceLines({ ...base, edges: [], neighbours: [], surface: { kind: 'sphere', centre: [1, 2, 3], radius: 12.5, diameter: 25 } });
>   assert.equal(sphere[0], 'Sphere, radius 12.5 mm, diameter 25 mm, centre 1,  2,  3');
>   const spline = faceLines({ ...base, edges: [], neighbours: [], placed: true, surface: { kind: 'b_spline', degrees: [3, 2], counts: [8, 6], rational: true } });
>   assert.deepEqual(spline, ['B-spline surface, degrees 3 and 2, 8 by 6 control points, with weights', "Moved from the part's own frame to the model's"]);
>
>   // A face of a basic shape of a design: the sizes the design states, each with its parameter, and
>   // the face as it is on the part. Its edges have no number, and its neighbours are shapes.
>   const sink: FaceNumbers = {
>     name: 'countersink C', placed: false, node: 12, kind: 'cone', side: 'side',
>     shape: { kind: 'cone', sizes: [
>       { what: 'diameter at the bottom', value: 6, param: 'c_diameter' },
>       { what: 'diameter at the top', value: 18 }, { what: 'height', value: 3.5 }] },
>     feature: { name: 'C', kind: 'countersunk_hole', role: 'countersink', number: 1, note: '12 wide at the top' },
>     surface: { kind: 'cone', axis: { point: [40, -25, 10], direction: [0, 0, 1] }, half_angle_degrees: 60, radii_at_ends: [3, 6] },
>     edges: [{ id: 0, kind: 'circle', radius: 6, diameter: 12, length: 37.699112 }],
>     neighbours: [{ node: 1, name: 'plate', kind: 'box', side: 'z+', surface: 'plane' }, { node: 10, name: '', kind: 'cylinder', side: 'side', surface: 'cylinder' }],
>   };
>   assert.deepEqual(sizeLines(sink), [
>     'countersink C: diameter at the bottom 6 mm (c_diameter), diameter at the top 18 mm, height 3.5 mm',
>     'C: 12 wide at the top',
>   ]);
>   assert.deepEqual(faceLines(sink), [
>     'Cone, half angle 60°, radii 3 mm and 6 mm at its ends',
>     'Axis through 40,  -25,  10 along 0,  0,  1',
>     'Edges: circle radius 6 mm, diameter 12 mm (37.699112 mm long)',
>     'Next to the z+ face of plate, the side face of cylinder 10',
>   ]);
>   // A face of a file has no sizes of a shape, and a design without worked-out faces has no face.
>   assert.deepEqual(sizeLines({ ...base, surface: { kind: 'plane', point: [0, 0, 0], normal: [0, 0, 1] } }), []);
>   assert.deepEqual(faceLines({ name: 'ball', placed: false, shape: { kind: 'sphere', sizes: [{ what: 'diameter', value: 8 }] } }), []);
>   assert.deepEqual(sizeLines({ name: '', placed: false, node: 4, shape: { kind: 'sphere', scale: 2, sizes: [{ what: 'diameter', value: 8 }] } }),
>     ['sphere 4: diameter 8 mm', 'Scaled by 2 in the model']);
> });
>
> test('parts and faces go off and on', () => {
>   const none: Off = new Set();
>   const faces = [0, 1, 2];
>   let off = switchMember(none, '3', faces, 1, false);
>   assert.deepEqual([isOff(off, '3', 0), isOff(off, '3', 1), isOff(off, '3')], [false, true, false]);
>   assert.ok(partlyOff(off, '3') && !partlyOff(off, '31'));
>   // The last face that goes off takes the part with it.
>   off = switchMember(switchMember(off, '3', faces, 0, false), '3', faces, 2, false);
>   assert.deepEqual([...off], ['3']);
>   assert.ok(!partlyOff(off, '3') && isOff(off, '3', 2));
>   // A face of a part that is off goes on alone.
>   off = switchMember(off, '3', faces, 2, true);
>   assert.deepEqual([...off].sort(), ['3/0', '3/1']);
>   // The part goes on with all of its faces, and off whatever its faces were. Others stay.
>   off = switchGroup(new Set([...off, '31', '4/0']), '3', true);
>   assert.deepEqual([...off].sort(), ['31', '4/0']);
>   assert.deepEqual([...switchGroup(new Set(['3/0']), '3', false)], ['3']);
> });
>
> test('what is off is found among the faces of the picture', () => {
>   const matrix = [0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1];
>   const places = [{ part: 0, path: 'top / a', matrix }, { part: 0, path: 'top / b', matrix }, { part: 1, path: 'top / c', matrix }];
>   const patches = [null, { part_index: 0, path: 'top/a', face: 0 }, { part_index: 0, path: 'top/a', face: 1 },
>     { part_index: 0, path: 'top/b', face: 0 }, { part_index: 1, path: 'elsewhere', face: 0 }];
>   let h = hidden(new Set(['0']), patches, places);
>   assert.deepEqual([[...h.faces], [...h.places]], [[1, 2], [1, 2]]);  // one place of a part, not the other
>   h = hidden(new Set(['1/0']), patches, places);
>   assert.deepEqual([[...h.faces], [...h.places]], [[3], []]);
>   h = hidden(new Set(['2']), patches, places);
>   assert.deepEqual([...h.faces], [4]);  // a part in one place only
>   // An edge goes with its place, or with the last of its faces.
>   h = hidden(new Set(['0/1', '1']), patches, places);
>   assert.deepEqual([h.edge(0, [0, 1]), h.edge(0, [1]), h.edge(0, []), h.edge(1, [0, 1])], [false, true, false, true]);
>   // The shapes of a design.
>   const shapes = [null, { path: '', node: 5 }, { path: '', node: 5 }, { path: '', node: 6 }];
>   assert.deepEqual([...hidden(new Set(['n5/2', 'n6']), shapes, []).faces], [2, 3]);
> });
> ```
<!-- context:end -->

## Connections
- [[BOUND_2]] - `imports` [EXTRACTED]
- [[FaceNumbers]] - `imports` [EXTRACTED]
- [[Hidden]] - `imports` [EXTRACTED]
- [[Off]] - `imports` [EXTRACTED]
- [[bound()]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[faceLines()]] - `imports` [EXTRACTED]
- [[hidden()]] - `imports` [EXTRACTED]
- [[hue()]] - `imports` [EXTRACTED]
- [[isOff()]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `imports` [EXTRACTED]
- [[niceStep()]] - `indirect_call` [INFERRED]
- [[partlyOff()]] - `imports` [EXTRACTED]
- [[plane()]] - `imports` [EXTRACTED]
- [[point()_1]] - `imports` [EXTRACTED]
- [[readPoint()]] - `imports` [EXTRACTED]
- [[ref_node_assert]] - `imports_from` [EXTRACTED]
- [[ref_node_test]] - `imports_from` [EXTRACTED]
- [[seamLine()]] - `imports` [EXTRACTED]
- [[sizeLines()]] - `imports` [EXTRACTED]
- [[switchGroup()]] - `imports` [EXTRACTED]
- [[switchMember()]] - `imports` [EXTRACTED]
- [[tree()]] - `imports` [EXTRACTED]
- [[unpack()]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252