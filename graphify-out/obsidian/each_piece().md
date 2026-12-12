---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L362"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# each_piece()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:362](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:362)

```cpp
// Shows `see` the nearest place on every piece below `from` that may be nearer than `limit()`,
// inside the face or not, the nearest boxes first. The point is at (x, y, z) + p. At the centre of
// a round face all its pieces are as near as each other. So that such a point does not take for
// ever, no more than `tries` pieces are looked at. False: that was not enough.
template <class Limit, class See>
FG_HD bool each_piece(const Patches& all, std::uint32_t from, double x, double y, double z, V3 p,
                      float allow, int& tries, const Limit& limit, const See& see) {
  const V3 at{static_cast<float>(x - all.x) + p.x, static_cast<float>(y - all.y) + p.y,
              static_cast<float>(z - all.z) + p.z};
  std::uint32_t stack[32];  // a tree halves its pieces at every level
  float when[32];
  int depth = 0;
  std::uint32_t now = from;
  for (;;) {
    bool here = true;
    while (here && (now & kIsPiece) == 0U) {
      const PieceNode& node = all.tree[now];
      float away[2];
      for (int k = 0; k < 2; ++k) {
        const V3 lo = node.lo[k];
        const V3 hi = node.hi[k];
        const V3 off{larger(larger(lo.x - at.x, at.x - hi.x), 0.0F),
                     larger(larger(lo.y - at.y, at.y - hi.y), 0.0F),
                     larger(larger(lo.z - at.z, at.z - hi.z), 0.0F)};
        away[k] = norm(off) - all.rough;
      }
      const int near = away[0] <= away[1] ? 0 : 1;
      const float most = limit();
      if (away[1 - near] <= most) {
        when[depth] = away[1 - near];
        stack[depth++] = node.child[1 - near];
      }
      here = away[near] <= most;
      now = node.child[near];
    }
    if (here) {
      if (--tries < 0) {
        return false;
      }
      const Piece& piece = all.pieces[now & ~kIsPiece];
      const V3 q{static_cast<float>(x - piece.x) + p.x, static_cast<float>(y - piece.y) + p.y,
                 static_cast<float>(z - piece.z) + p.z};
      const PatchFootF f = patch_foot(all, piece, q, allow, limit());
      if (f.low <= limit()) {
        see(f);
      }
    }
    do {
      --depth;
    } while (depth >= 0 && when[depth] > limit());
    if (depth < 0) {
      return true;
    }
    now = stack[depth];
  }
}
```
<!-- context:end -->

## Connections
- [[dot-pieces_of()]] - `calls` [INFERRED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[evaluate()_5]] - `calls` [INFERRED]
- [[larger()]] - `calls` [INFERRED]
- [[patch_foot()]] - `calls` [EXTRACTED]
- [[uint32_t_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60