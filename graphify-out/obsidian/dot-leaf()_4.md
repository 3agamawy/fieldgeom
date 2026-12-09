---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L712"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::leaf` · in [[patch.cpp]] · [src/brep/patch.cpp:712](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:712)

```cpp
  void leaf(const PatchFace::Leaf& l) {
    if (away(l.box) > best_) {
      return;
    }
    Part parts[kMostParts];
    parts[0] = {l.u0, l.u1, l.v0, l.v1, l.cut && trimmed_, 0};
    const Control* from = &f_.points_[l.first];
    std::copy(from, from + size_, room(0));
    int count = 1;
    while (count > 0) {
      const Part part = parts[--count];
      Control* c = room(count);
      const int by = settle(part, c);
      if (by < 0) {
        continue;
      }
      // Cut in two. The half whose middle is nearer is looked at first, so it goes on top.
      Part half[2] = {part, part};
      ++half[0].depth;
      ++half[1].depth;
      if (by == 0) {
        half[0].u1 = half[1].u0 = 0.5 * (part.u0 + part.u1);
      } else {
        half[0].v1 = half[1].v0 = 0.5 * (part.v0 + part.v1);
      }
      Control* low = room(kMostParts);
      Control* high = room(kMostParts + 1);
      patch::halve(c, f_.surface_.du, f_.surface_.dv, by, low, high);
      const bool first = middle(low) <= middle(high);
      for (const int k : {first ? 1 : 0, first ? 0 : 1}) {
        Part& h = half[k];
        if (h.cut && !f_.meets(h.u0, h.u1, h.v0, h.v1)) {
          if (f_.inside(0.5 * (h.u0 + h.u1), 0.5 * (h.v0 + h.v1)) != Tri::Yes) {
            continue;
          }
          h.cut = false;
        }
        if (count >= kMostParts) {
          // Never met: a part is at most kDeepest deep. What is left out must still be told.
          add({0.0, kInf, p_, {}, h.u0, h.v0, 0});
          continue;
        }
        const Control* kept = k == 0 ? low : high;
        std::copy(kept, kept + size_, room(count));
        parts[count++] = h;
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_13]] - `calls` [EXTRACTED]
- [[dot-away()]] - `calls` [EXTRACTED]
- [[dot-middle()_1]] - `calls` [EXTRACTED]
- [[dot-room()_2]] - `calls` [EXTRACTED]
- [[dot-run()_14]] - `calls` [EXTRACTED]
- [[dot-settle()_1]] - `calls` [EXTRACTED]
- [[Leaf_6]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153