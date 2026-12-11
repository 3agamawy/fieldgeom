---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L202"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# zero_in()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:202](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:202)

```cpp
template <class R>
bool zero_in(const B<R>& b) {
  return !(b.lo > R(0) || b.hi < R(0));
}
```
<!-- context:end -->

## Connections
- [[B_10]] - `references` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[gpu_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95