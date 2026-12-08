---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 247"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_247
---

# Quick

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:47)

```cpp
// The formula in float32, as the GPU runs it (prim/formula.h), held against the true distance.
struct Quick {
  fg::compile::Formula formula;
  std::size_t asked = 0;
  std::size_t exact = 0;
  std::size_t side = 0;  // of the others, those that know the side
  std::size_t wrong = 0;
  double most = 0.0;  // the largest bound of an exact answer

  explicit Quick(const fg::compile::Program& program) {
    std::string why;
    EXPECT_TRUE(fg::compile::make_formula(program, formula, why)) << why;
  }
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
};
```
<!-- context:end -->

## Connections
- [[dot-Quick()]] - `method` [EXTRACTED]
- [[dot-ask()_1]] - `method` [EXTRACTED]
- [[Formula_7]] - `references` [EXTRACTED]
- [[asked]] - `defines` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[exact_5]] - `defines` [EXTRACTED]
- [[formula_8]] - `defines` [EXTRACTED]
- [[most]] - `defines` [EXTRACTED]
- [[side_6]] - `defines` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]
- [[wrong_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_247