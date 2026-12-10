---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# sound()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:95)

```cpp
bool sound(const std::vector<double>& knots, std::size_t count, int degree) {
  const auto p = static_cast<std::size_t>(degree);
  if (count < p + 1 || knots.size() != count + p + 1) {
    return false;
  }
  for (std::size_t i = 0; i < knots.size(); ++i) {
    if (!std::isfinite(knots[i]) || (i > 0 && knots[i] < knots[i - 1])) {
      return false;
    }
  }
  // A knot inside the range that counts more than `degree` times is a break.
  for (std::size_t i = p + 1; i + p + 1 < knots.size(); ++i) {
    if (knots[i] > knots[p] && knots[i + p] < knots[count] && knots[i + p] == knots[i]) {
      return false;
    }
  }
  return knots[count] > knots[p];
}
```
<!-- context:end -->

## Connections
- [[from_spline()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]
- [[size_t_13]] - `references` [EXTRACTED]
- [[vector_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190