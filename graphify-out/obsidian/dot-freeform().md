---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L569"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .freeform()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:569](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:569)

```cpp
  // A freeform face is a set of pieces. What no piece stands for is a box: where that may be
  // nearest, the reference is asked.
  void freeform(const PFace& f) {
    cut_into_pieces(*f.free, d_.flip * f.sense, mid_, norm(d_.info.bounds.hi - d_.info.bounds.lo),
                    pieces_);
    for (const PartOfFace& p : pieces_.parts) {
      const std::uint32_t k = box(brick::kPatch, p.box);
      t_.curves[k].off = p.error + brick::kPatchSlope;
      const std::uint32_t at = use(k, {}, f.model_face);
      t_.uses[at].by = p.tree;
      t_.entries.push_back(at);
    }
    for (const Box3& part : pieces_.rest) {
      t_.entries.push_back(use(box(brick::kRedo, part), {}, f.model_face));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-box()]] - `calls` [EXTRACTED]
- [[dot-use()_5]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[cut_into_pieces()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_157