---
source_file: "apps/web/test/look.test.ts"
type: "code"
community: "Community 4"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# look.test.ts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/test/look.test.ts](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/look.test.ts) · 78 lines

Recent commits:

- 2026-12-09 · `4d1b40515` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

> [!abstract]- Full source (78 lines)
> ```text
> import assert from 'node:assert/strict';
> import { test } from 'node:test';
>
> import { unpack } from '../src/data.ts';
> import { bound, hue, mm, niceStep, plane, point, readPoint, seamLine, tree } from '../src/look.ts';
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
> ```
<!-- context:end -->

## Connections
- [[BOUND_2]] - `imports` [EXTRACTED]
- [[bound()]] - `imports` [EXTRACTED]
- [[data.ts]] - `imports_from` [EXTRACTED]
- [[hue()]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports_from` [EXTRACTED]
- [[mm()_1]] - `imports` [EXTRACTED]
- [[niceStep()]] - `indirect_call` [INFERRED]
- [[plane()]] - `imports` [EXTRACTED]
- [[point()_2]] - `imports` [EXTRACTED]
- [[readPoint()]] - `imports` [EXTRACTED]
- [[ref_node_assert]] - `imports_from` [EXTRACTED]
- [[ref_node_test]] - `imports_from` [EXTRACTED]
- [[seamLine()]] - `imports` [EXTRACTED]
- [[tree()]] - `imports` [EXTRACTED]
- [[unpack()]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4