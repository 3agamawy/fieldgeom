---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# make_stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:54)

```cpp
// A stretch from parameter t0 over `span`, on a line, a circle or an ellipse.
Stretch make_stretch(CurveKind kind, const Frame3& f, double a, double b, double t0, double span) {
  Stretch st;
  st.kind = kind;
  st.frame = f;
  st.a = a;
  st.b = kind == CurveKind::Circle ? a : b;
  if (kind == CurveKind::Line) {
    st.t0 = t0;
    st.t1 = t0 + span;
    return st;
  }
  st.d0 = {std::cos(t0), std::sin(t0)};
  st.d1 = {std::cos(t0 + span), std::sin(t0 + span)};
  st.sweep = sweep_of(span);
  if (st.sweep == Sweep::Full) {
    st.d1 = st.d0;
  }
  return st;
}
```
<!-- context:end -->

## Connections
- [[CurveKind]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[random_case()]] - `calls` [EXTRACTED]
- [[sweep_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers