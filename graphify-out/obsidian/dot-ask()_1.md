---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 247"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_247
---

# .ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:54)

```cpp
  void ask(const std::string& name, const Vec3& p, const fg::eval::Sample& truth) {
    namespace f = fg::prim::formula;
    const f::View view = formula.view();
    const f::Answer a = f::evaluate(view, f::point(view, p.x, p.y, p.z));
    const double lo = a.lo;
    const double hi = a.hi;
    const double allowed = truth.error_bound;
    const bool right = lo <= truth.value + allowed && hi >= truth.value - allowed;
    if (a.state == f::kExact) {
      exact += 0.5 * (hi - lo) <= 1e-3 ? 1 : 0;
      most = std::max(most, 0.5 * (hi - lo));
    } else if (a.state == f::kSide) {
      ++side;
    }
    ++asked;
    if (!right && ++wrong <= 3) {
      ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): float32 " << lo
                    << " to " << hi << ", the truth " << truth.value;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-view()_1]] - `calls` [INFERRED]
- [[Quick]] - `method` [EXTRACTED]
- [[Sample_11]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[string_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_247