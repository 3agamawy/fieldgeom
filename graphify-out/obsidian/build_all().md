---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L1085"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# build_all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:1085](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:1085)

```cpp
// Everything, from the tables to the sides. `patches`: the pieces, where `run` can read them.
// `view` is then complete, but for View::fine.
template <class Exec>
void build_all(Exec& run, const Tables& t, const Patches& patches, Tree<Exec>& tree, View& view) {
  const bool freeform = !t.pieces.empty();  // without, the GPU's code is faster
  typename Exec::template Array<FaceT<float>> faces32(run);
  typename Exec::template Array<CurveT<float>> curves32(run);
  typename Exec::template Array<UseT<float>> uses32(run);
  typename Exec::template Array<FaceT<double>> faces(run);
  typename Exec::template Array<CurveT<double>> curves(run);
  typename Exec::template Array<UseT<double>> uses(run);
  typename Exec::template Array<u32> ends(run);
  const PartsT<float> parts{run.put(faces32, t.faces32), run.put(curves32, t.curves32),
                            run.put(uses32, t.uses32), run.put(ends, t.ends)};
  const PartsT<double> exact{run.put(faces, t.faces), run.put(curves, t.curves),
                             run.put(uses, t.uses), parts.ends};
  Level<Exec> root(run);
  std::vector<u32> face, vote0{0}, vote;
  for (u32 i = 0; i < t.faces.size(); ++i) {
    const FaceT<double>& f = t.faces[i];
    face.push_back(f.count == 0U ? i | kInBit : i);
    for (u32 k = 0; k < f.count; ++k) {
      vote.push_back(f.first + k);
    }
    vote0.push_back(static_cast<u32>(vote.size()));
  }
  run.put(root.place, std::vector<Place>{Place{0, 0, 0, 0}});
  run.put(root.upper, std::vector<float>{kOff});
  run.put(root.block, std::vector<u32>{0});
  run.put(root.face0, std::vector<u32>{0, static_cast<u32>(face.size())});
  run.put(root.use0, std::vector<u32>{0, static_cast<u32>(t.entries.size())});
  run.put(root.face, face);
  run.put(root.vote0, vote0);
  run.put(root.vote, vote);
  run.put(root.use, t.entries);
  root.cells = 1;
  if (run.ok()) {
    build_tree(run, t.plan, parts, exact, patches, freeform, root, tree);
  }
  view = t.view;
  view.patches = patches;
  view.grid = tree.grid.data();
  view.nodes = tree.nodes.data();
  view.cells = tree.cells.data();
  view.words = tree.words.data();
  view.grid_level = tree.grid_level;
  if (run.ok()) {
    if (freeform) {
      sides<true>(run, t.plan, view, tree);
    } else {
      sides<false>(run, t.plan, view, tree);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-make()_1]] - `calls` [INFERRED]
- [[Patches]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[View_17]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[build_tree()]] - `calls` [EXTRACTED]
- [[sides()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66