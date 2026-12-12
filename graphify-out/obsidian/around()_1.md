---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:57)

```cpp
// `rounded` is the operation rounded to nearest, `left` has the sign of (exact - rounded).
template <class R>
Exact<R> around(R rounded, R left) {
  if (!usable(rounded) || !std::isfinite(left)) return {};
  if (left == R(0)) return {rounded, rounded, true};
  return left > R(0) ? Exact<R>{rounded, above(rounded), true}
                     : Exact<R>{below(rounded), rounded, true};
}
```
<!-- context:end -->

## Connections
- [[Exact]] - `references` [EXTRACTED]
- [[above()_1]] - `calls` [EXTRACTED]
- [[below()_1]] - `calls` [EXTRACTED]
- [[exact()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[usable()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95