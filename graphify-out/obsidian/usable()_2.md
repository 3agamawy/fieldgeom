---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# usable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:51)

```cpp
template <class R>
bool usable(R x) {
  return std::isfinite(x) && (x == R(0) || std::fabs(x) >= std::numeric_limits<R>::min());
}
```
<!-- context:end -->

## Connections
- [[around()_1]] - `calls` [EXTRACTED]
- [[exact()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95