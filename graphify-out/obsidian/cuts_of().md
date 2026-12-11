---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 190"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# cuts_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:85)

```cpp
std::vector<double> cuts_of(const std::vector<double>& knots, std::size_t count, int degree) {
  std::vector<double> out;
  for (std::size_t k = static_cast<std::size_t>(degree); k <= count; ++k) {
    if (out.empty() || knots[k] > out.back()) {
      out.push_back(knots[k]);
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[from_spline()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]
- [[size_t_17]] - `references` [EXTRACTED]
- [[vector_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190