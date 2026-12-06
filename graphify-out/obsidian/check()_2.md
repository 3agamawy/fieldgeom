---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L432"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:432](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:432)

```cpp
std::vector<Status> check(const graph::Shape& shape, const compile::Program* program,
                          const CheckOptions& options) {
  Checker checker(shape, program, options);
  std::vector<Status> out;
  for (const Feature& f : shape.features.list) {
    out.push_back(checker.of(f));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[CheckOptions]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Shape_12]] - `references` [EXTRACTED]
- [[Status_5]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[vector_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds