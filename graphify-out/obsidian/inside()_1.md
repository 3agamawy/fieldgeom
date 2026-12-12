---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 277"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:71](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:71)

```text
// PatchFace::inside, with the parameters in millimetres.
__device__ int inside(const View& v, std::uint32_t root, const float (&p)[2]) {
  const auto away = [&](const SideNode& n) {
    const float x = fmaxf(fmaxf(n.lo[0] - p[0], p[0] - n.hi[0]), 0.0F);
    const float y = fmaxf(fmaxf(n.lo[1] - p[1], p[1] - n.hi[1]), 0.0F);
    return sqrtf(x * x + y * y) * (1.0F - 4.0F * kEps);
  };
  float best = kFar;
  std::uint32_t which = kNone;
  float part = 0.0F;
  std::uint32_t stack[32];
  int depth = 0;
  stack[depth++] = root;
  while (depth > 0) {
    const SideNode& node = v.side_nodes[stack[--depth]];
    if (away(node) > fmaxf(best, node.band)) {
      continue;
    }
    if (node.child[0] != kNone) {
      const bool left = away(v.side_nodes[node.child[0]]) <= away(v.side_nodes[node.child[1]]);
      stack[depth++] = node.child[left ? 1 : 0];
      stack[depth++] = node.child[left ? 0 : 1];
      continue;
    }
    for (std::uint32_t i = 0; i < node.count; ++i) {
      const Side& e = v.sides[node.first + i];
      const float d[2] = {e.b[0] - e.a[0], e.b[1] - e.a[1]};
      const float len2 = d[0] * d[0] + d[1] * d[1];
      const float run = (p[0] - e.a[0]) * d[0] + (p[1] - e.a[1]) * d[1];
      const float at = len2 > 0.0F ? fminf(fmaxf(run / len2, 0.0F), 1.0F) : 0.0F;
      const float x = p[0] - e.a[0] - at * d[0];
      const float y = p[1] - e.a[1] - at * d[1];
      const float off = sqrtf(x * x + y * y);
      if (off <= e.band) {
        return kMaybe;
      }
      if (off < best) {
        best = off;
        which = node.first + i;
        part = at;
      }
    }
  }
  if (which == kNone) {
    return kMaybe;
  }
  const Side& e = v.sides[which];
  const bool left = cross2(e.a, e.b, p) > 0.0F;
  const std::uint32_t other = part <= 0.0F ? e.before : (part >= 1.0F ? e.after : kNone);
  if (other == kNone) {
    return left ? kYes : kNo;
  }
  const Side& o = v.sides[other];
  const bool also = cross2(o.a, o.b, p) > 0.0F;
  const Side& in = part <= 0.0F ? o : e;
  const Side& out = part <= 0.0F ? e : o;
  const float turn =
      (in.b[0] - in.a[0]) * (out.b[1] - out.a[1]) - (in.b[1] - in.a[1]) * (out.b[0] - out.a[0]);
  return (turn > 0.0F ? left && also : left || also) ? kYes : kNo;
}
```
<!-- context:end -->

## Connections
- [[View_2]] - `references` [EXTRACTED]
- [[cross2()_1]] - `calls` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[look()_1]] - `calls` [EXTRACTED]
- [[uint32_t_60]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277