---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L435"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_95
---

# grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:435](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:435)

```cpp
// Builds the children of the parents [p0, p1). Cells that are done go into the tree, the others
// into `next`.
template <class Exec>
void grow(Exec& run, const Plan& plan, const PartsT<float>& parts, const PartsT<double>& exact,
          const Patches& patches, const Level<Exec>& from, u32 p0, u32 p1, Level<Exec>& next,
          Tree<Exec>& tree) {
  using Counts = typename Exec::template Array<u32>;
  const u32 children = 8 * (p1 - p0);
  Batch b{};
  b.plan = plan;
  b.parts = parts;
  b.exact = exact;
  b.patches = patches;
  b.parent = from.place.data();
  b.parent_upper = from.upper.data();
  b.parent_block = from.block.data();
  b.face0 = from.face0.data();
  b.use0 = from.use0.data();
  b.face = from.face.data();
  b.vote0 = from.vote0.data();
  b.vote = from.vote.data();
  b.use = from.use.data();
  b.p0 = p0;

  typename Exec::template Array<Place> place(run);
  typename Exec::template Array<CellSum> cell(run);
  typename Exec::template Array<Fate> fate(run);
  Counts item0(run), seg0(run);
  b.place = place.resize(children);
  b.cell = cell.resize(children);
  b.fate = fate.resize(children);
  b.item0 = item0.resize(children + 1);
  b.seg0 = seg0.resize(children + 1);
  run(children, [=] FG_STEP(u32 i) {
    const u32 p = b.parent_of(i);
    const Place& at = b.parent[p];
    b.place[i] = {2 * at.x + (i & 1U), 2 * at.y + ((i >> 1) & 1U), 2 * at.z + ((i >> 2) & 1U),
                  at.level + 1};
    b.item0[i] = chunks(b.use0[p + 1] - b.use0[p]);
    b.seg0[i] = b.face0[p + 1] - b.face0[p];
  });
  const u32 items = scan(run, b.item0, children);
  const u32 segs = scan(run, b.seg0, children);
  Counts item_of(run), seg_of(run), stay(run), keep(run), part0(run);
  typename Exec::template Array<CellSum> item(run);
  typename Exec::template Array<FaceSum> seg(run);
  typename Exec::template Array<Anchors<float>> rim(run);
  b.item_of = item_of.resize(items);
  b.item = item.resize(items);
  b.stay = stay.resize(items + 1);
  b.seg_of = seg_of.resize(segs);
  b.seg = seg.resize(segs);
  b.rim = rim.resize(segs);
  b.keep = keep.resize(segs + 1);
  b.part0 = part0.resize(segs + 1);
  if (!run.ok()) {
    return;
  }
  owners(run, b.item0, children, b.item_of);
  owners(run, b.seg0, children, b.seg_of);

  // How near the edges and corners are to the centre of the child.
  run(items, [=] FG_STEP(u32 i) {
    const u32 child = b.item_of[i];
    const u32 p = b.parent_of(child);
    const P<float> c = b.centre(child);
    CellSum s;
    s.near.count = 0;
    s.upper = kOff;
    const u32 at = b.use0[p] + (i - b.item0[child]) * kChunk;
    for (u32 k = at; k < at + kChunk && k < b.use0[p + 1]; ++k) {
      const UseT<float>& u = b.parts.uses[b.use[k]];
      const CurveT<float>& curve = b.parts.curves[u.curve];
      if (curve.kind == kDark || curve.kind == kRedo) {
        continue;
      }
      const NearT<float> n = near_to(curve, u.n, c);
      const float err = curve.err + curve.off;
      if (curve.kind == kPatch) {
        const float reach = smaller(s.upper, b.parent_upper[p] + 2.0F * b.H(child)) + b.pad(err);
```
*… 323 more lines: [include/fieldgeom/brep/brick_tree.h:432-834](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:432)*
<!-- context:end -->

## Connections
- [[dot-H()]] - `calls` [INFERRED]
- [[dot-centre()_1]] - `calls` [INFERRED]
- [[dot-corners()_4]] - `calls` [INFERRED]
- [[dot-decide()]] - `calls` [INFERRED]
- [[dot-face_of()]] - `calls` [INFERRED]
- [[dot-faces_from()]] - `calls` [INFERRED]
- [[dot-feet()]] - `calls` [INFERRED]
- [[dot-is_open()]] - `calls` [INFERRED]
- [[dot-on_patch()]] - `calls` [INFERRED]
- [[dot-pad()]] - `calls` [INFERRED]
- [[dot-parent_of()]] - `calls` [INFERRED]
- [[dot-ref_of()]] - `calls` [INFERRED]
- [[dot-use_stays()]] - `calls` [INFERRED]
- [[dot-uses_from()]] - `calls` [INFERRED]
- [[dot-vote_stays()]] - `calls` [INFERRED]
- [[dot-votes_from()]] - `calls` [INFERRED]
- [[dot-write()_3]] - `calls` [INFERRED]
- [[Level]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_tree()]] - `calls` [EXTRACTED]
- [[centre_of()]] - `calls` [EXTRACTED]
- [[chunks()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [INFERRED]
- [[held()]] - `calls` [INFERRED]
- [[larger()]] - `calls` [INFERRED]
- [[near_to()]] - `calls` [INFERRED]
- [[owners()]] - `calls` [EXTRACTED]
- [[scan()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[spread()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_95