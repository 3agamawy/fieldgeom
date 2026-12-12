---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# inside_trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:100)

```cpp
// Is the place at p inside the face? As PatchFace::inside (patch_trim.cpp). kEdgeOpen: too close to
// the boundary to tell. The boundary passes within `near` of p.
FG_HD int inside_trim(const Patches& all, std::uint32_t root_node, const float* p, float& near) {
  const auto away = [p](const TrimNode& n) {
    const float x = larger(larger(n.lo[0] - p[0], p[0] - n.hi[0]), 0.0F);
    const float y = larger(larger(n.lo[1] - p[1], p[1] - n.hi[1]), 0.0F);
    return root(x * x + y * y) * 0.999999F;
  };
  float best = kFar;
  std::uint32_t which = kNoTrim;
  float part = 0.0F;
  std::uint32_t stack[32];
  int depth = 0;
  stack[depth++] = root_node;
  while (depth > 0) {
    const TrimNode& node = all.nodes[stack[--depth]];
    if (away(node) > larger(best, node.band)) {
      continue;
    }
    if (node.child[0] != kNoTrim) {
      const bool left = away(all.nodes[node.child[0]]) <= away(all.nodes[node.child[1]]);
      stack[depth++] = node.child[left ? 1 : 0];
      stack[depth++] = node.child[left ? 0 : 1];
      continue;
    }
    for (std::uint32_t i = node.first; i < node.first + node.count; ++i) {
      const TrimSide& e = all.sides[i];
      const float dx = e.b[0] - e.a[0];
      const float dy = e.b[1] - e.a[1];
      const float len2 = dx * dx + dy * dy;
      const float run = (p[0] - e.a[0]) * dx + (p[1] - e.a[1]) * dy;
      const float at = len2 > 0.0F ? smaller(larger(run / len2, 0.0F), 1.0F) : 0.0F;
      const float x = p[0] - e.a[0] - at * dx;
      const float y = p[1] - e.a[1] - at * dy;
      const float off = root(x * x + y * y);
      if (off <= e.band) {
        near = 2.0F * e.band;
        return kEdgeOpen;
      }
      if (off < best) {
        best = off;
        which = i;
        part = at;
      }
    }
  }
  if (which == kNoTrim) {
    near = kFar;
    return kEdgeOpen;
  }
  const TrimSide& e = all.sides[which];
  near = best + e.band;
  const bool left = cross2(e.a, e.b, p) > 0.0F;
  const std::uint32_t other = part <= 0.0F ? e.before : (part >= 1.0F ? e.after : kNoTrim);
  if (other == kNoTrim) {
    return left ? kHere : kNotHere;
  }
  // The nearest place is a corner. Where the boundary turns left there, the face is what lies to
  // the left of both sides. Where it turns right, what lies to the left of either.
  const TrimSide& o = all.sides[other];
  const bool also = cross2(o.a, o.b, p) > 0.0F;
  const TrimSide& in = part <= 0.0F ? o : e;
  const TrimSide& out = part <= 0.0F ? e : o;
  const float turn =
      (in.b[0] - in.a[0]) * (out.b[1] - out.a[1]) - (in.b[1] - in.a[1]) * (out.b[0] - out.a[0]);
  return (turn > 0.0F ? left && also : left || also) ? kHere : kNotHere;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[cross2()_2]] - `calls` [EXTRACTED]
- [[larger()]] - `calls` [INFERRED]
- [[patch_foot()]] - `calls` [EXTRACTED]
- [[root_11]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60