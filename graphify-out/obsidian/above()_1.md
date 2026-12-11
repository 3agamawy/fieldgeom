---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# above()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:36)

```cpp
template <class R>
R above(R x) {
  return std::nextafter(x, std::numeric_limits<R>::infinity());
}
```
<!-- context:end -->

## Connections
- [[around()_1]] - `calls` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[special_values()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95