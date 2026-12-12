---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L1016"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# build_tree()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:1016](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:1016)

```cpp
// `root`: one cell, the whole cube, with everything in its lists.
template <class Exec>
void build_tree(Exec& run, const Plan& plan, const PartsT<float>& parts,
                const PartsT<double>& exact, const Patches& patches, bool freeform,
                Level<Exec>& root, Tree<Exec>& tree) {
  // How much may be in hand at once: candidate faces, and candidates of every other kind. The
  // bits do not depend on it.
  constexpr std::uint64_t kFaces = Exec::kFaces;
  constexpr std::uint64_t kOthers = 16 * kFaces;
  Level<Exec> other(run);
  Level<Exec>* from = &root;
  Level<Exec>* next = &other;
  tree.blocks = 1;
  while (from->cells != 0 && run.ok()) {
    next->cells = 0;
    const std::vector<u32> face0 = run.copy(from->face0.data(), from->cells + 1);
    const std::vector<u32> use0 = run.copy(from->use0.data(), from->cells + 1);
    const std::vector<u32> vote0 = run.copy(from->vote0.data(), face0.back() + 1);
    for (u32 p0 = 0; p0 < from->cells && run.ok();) {
      u32 p1 = p0 + 1;
      while (p1 < from->cells && p1 - p0 < (1U << 16) &&
             8 * std::uint64_t{face0[p1 + 1] - face0[p0]} <= kFaces &&
             8 * (std::uint64_t{use0[p1 + 1] - use0[p0]} +
                  std::uint64_t{vote0[face0[p1 + 1]] - vote0[face0[p0]]}) <=
                 kOthers) {
        ++p1;
      }
      if (freeform) {
        grow<true>(run, plan, parts, exact, patches, *from, p0, p1, *next, tree);
      } else {
        grow<false>(run, plan, parts, exact, patches, *from, p0, p1, *next, tree);
      }
      p0 = p1;
    }
    std::swap(from, next);
  }
  if (run.ok()) {
    lay_out(run, plan.deepest, tree);
  }
}
```
<!-- context:end -->

## Connections
- [[Level]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `calls` [EXTRACTED]
- [[grow()_2]] - `calls` [EXTRACTED]
- [[lay_out()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66