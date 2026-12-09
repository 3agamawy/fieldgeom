---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L301"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# answer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:301](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:301)

```text
__device__ Answer answer(const View& v, const double4& query) {
  const double3 at = make_double3(query.x, query.y, query.z);
  const float3 p = make_float3(float(at.x - v.centre[0]), float(at.y - v.centre[1]),
                               float(at.z - v.centre[2]));
  const float rough = 2.0F * kEps * (fabsf(p.x) + fabsf(p.y) + fabsf(p.z));
  State state;
  state.best = float(query.w) * (1.0F + 2.0F * kEps);
  float open_at = kFar;  // a place that is not settled, and may be this near
  std::uint32_t stack[48];
  float when[48];
  int depth = 0;
  int looks = 0;
  std::uint32_t now = 0;
  for (;;) {
    // Down to a piece.
    while ((now & kIsPiece) == 0) {
      const Node& node = v.nodes[now];
      float away[2];
      for (int k = 0; k < 2; ++k) {
        const float x = fmaxf(fmaxf(node.lo[k][0] - p.x, p.x - node.hi[k][0]), 0.0F);
        const float y = fmaxf(fmaxf(node.lo[k][1] - p.y, p.y - node.hi[k][1]), 0.0F);
        const float z = fmaxf(fmaxf(node.lo[k][2] - p.z, p.z - node.hi[k][2]), 0.0F);
        away[k] = sqrtf(x * x + y * y + z * z) * (1.0F - 4.0F * kEps) - rough;
      }
      const int near = away[0] <= away[1] ? 0 : 1;
      if (away[1 - near] <= state.best) {
        when[depth] = away[1 - near];
        stack[depth++] = node.child[1 - near];
      }
      if (away[near] <= state.best) {
        now = node.child[near];
        continue;
      }
      now = kNone;
      break;
    }
    if (now != kNone) {
      look(v, v.pieces[now & ~kIsPiece], at, state, open_at);
      ++looks;
    }
    do {
      --depth;
    } while (depth >= 0 && when[depth] > state.best);
    if (depth < 0 || looks > 4000) {
      break;
    }
    now = stack[depth];
  }
  Answer out{kFar, state.best, 0, 0, std::uint16_t(looks)};
  bool first = true;
  if (float(query.w) * (1.0F - 2.0F * kEps) <= state.best) {
    out.lo = float(query.w) * (1.0F - 2.0F * kEps);
    first = false;
  }
  for (int i = 0; i < state.count; ++i) {
    if (state.lo[i] > state.best) {
      continue;
    }
    out.lo = fminf(out.lo, state.lo[i]);
    out.side = first || out.side == state.side[i] ? std::int8_t(state.side[i]) : std::int8_t(0);
    first = false;
  }
  out.open = open_at <= state.best || looks > 4000 ||
                     out.hi - out.lo > 1e-4F
                 ? 1
                 : 0;
  return out;
}
```
<!-- context:end -->

## Connections
- [[View_2]] - `references` [EXTRACTED]
- [[ask()_2]] - `calls` [EXTRACTED]
- [[double4]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[look()_1]] - `calls` [EXTRACTED]
- [[search()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286