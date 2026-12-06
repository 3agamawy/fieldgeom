---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:74)

```cpp
Vec3 at(const Stretch& st, double t) {
  if (st.kind == CurveKind::Line) {
    return st.frame.origin + t * st.frame.x;
  }
  return st.frame.origin + st.a * std::cos(t) * st.frame.x + st.b * std::sin(t) * st.frame.y;
}
```
<!-- context:end -->

## Connections
- [[Stretch]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brute_nearest()_1]] - `calls` [EXTRACTED]
- [[expect_nearest()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan