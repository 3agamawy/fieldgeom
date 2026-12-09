---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 168"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_168
---

# step_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:49)

```cpp
f::Step step_of(const Shape& s, const double* centre) {
  f::Step out{};
  bool straight = true;  // the axes are world axes, maybe in another order
  out.upright = 1;
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      const float t = out.turn[4 * i + j] = static_cast<float>(s.turn[i][j]);
      straight = straight && (t == 0.0F || t == 1.0F || t == -1.0F);
      if (t != (i == j ? 1.0F : 0.0F)) out.upright = 0;
    }
    out.at[i] = static_cast<float>(s.at[i] - centre[i]);
    out.rest[i] = static_cast<float>(s.at[i] - centre[i] - static_cast<double>(out.at[i]));
  }
  double size = 0.0;
  for (int i = 0; i < 4; ++i) {
    out.k[i] = static_cast<float>(s.k[i]);
    size += s.kind == 0 && i < 3 ? 0.0 : std::fabs(s.k[i]);
  }
  out.round = static_cast<float>(s.round);
  size += s.round;
  out.shape = static_cast<std::uint16_t>(s.kind);
  out.size = static_cast<float>(size * (1.0 + 1e-6));
  // Bringing the point into the shape's frame rounds too, and so does putting the two ends on.
  out.off = static_cast<float>(1.25 * kU * (kRoundings[s.kind] + (straight ? 3.0 : 10.0)));
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-leaf()_2]] - `calls` [EXTRACTED]
- [[Shape_13]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_168