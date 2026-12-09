---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 247"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_247
---

# .ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:71)

```cpp
  void ask(const std::string& name, const Vec3& p, const fg::eval::Sample& truth) {
    namespace f = fg::prim::formula;
    const f::View view = formula.view();
    f::View mapped = with_edges.view();
    mapped.map = map.empty() ? nullptr : map.data();
    const f::Point at = f::point(view, p.x, p.y, p.z);
    const f::Slot all = f::run(view, at);
    const f::Slot some = f::run(mapped, at);
    other_bits += std::memcmp(&all, &some, sizeof all) == 0 ? 0 : 1;
    for (const bool edges : {false, true}) {
      const f::Answer a = f::evaluate(edges ? mapped : view, at);
      const double lo = a.lo;
      const double hi = a.hi;
      const double allowed = truth.error_bound;
      const bool right = lo <= truth.value + allowed && hi >= truth.value - allowed;
      if (a.state == f::kExact) {
        (edges ? exact_by_edges : exact) += 0.5 * (hi - lo) <= 1e-3 ? 1 : 0;
        most = std::max(most, 0.5 * (hi - lo));
      } else if (a.state == f::kSide && !edges) {
        ++side;
      }
      if (!right && ++wrong <= 3) {
        ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): float32 " << lo
                      << " to " << hi << (edges ? " by the edges" : "") << ", the truth "
                      << truth.value;
      }
    }
    ++asked;
  }
```
<!-- context:end -->

## Connections
- [[dot-view()_1]] - `calls` [INFERRED]
- [[Quick]] - `method` [EXTRACTED]
- [[Sample_17]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[string_80]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_247