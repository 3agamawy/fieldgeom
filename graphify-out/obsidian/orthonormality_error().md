---
source_file: "src/core/vec.cpp"
type: "code"
community: "Community 284"
location: "L43"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_284
---

# orthonormality_error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.cpp]] · [src/core/vec.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/vec.cpp:43)

```cpp
double orthonormality_error(const Frame3& f) {
  const double e[] = {std::fabs(norm(f.x) - 1.0), std::fabs(norm(f.y) - 1.0),
                      std::fabs(norm(f.z) - 1.0), std::fabs(dot(f.x, f.y)),
                      std::fabs(dot(f.y, f.z)),   std::fabs(dot(f.z, f.x))};
  return *std::max_element(std::begin(e), std::end(e));
}
```
<!-- context:end -->

## Connections
- [[dot-transform_of()]] - `calls` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[dot()_4]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[placed()_1]] - `calls` [INFERRED]
- [[vec.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_284