---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L215"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# some_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:215](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:215)

```cpp
// ------------------------------------------------------------------- load and evaluate
std::vector<fg::Vec3> some_points(int count, std::uint64_t seed) {
  std::mt19937_64 rng(seed);
  std::uniform_real_distribution<double> x(-40.0, 120.0);
  std::uniform_real_distribution<double> y(-40.0, 100.0);
  std::uniform_real_distribution<double> z(-70.0, 40.0);
  std::vector<fg::Vec3> out;
  for (int i = 0; i < count; ++i) out.push_back({x(rng), y(rng), z(rng)});
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_28]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_33]] - `references` [EXTRACTED]
- [[vector_104]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity