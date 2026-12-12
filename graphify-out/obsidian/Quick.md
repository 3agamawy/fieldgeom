---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 195"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_195
---

# Quick

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:49)

```cpp
// The formula in float32, as the GPU runs it (prim/formula.h), held against the true distance. With
// the edges of the design and without them.
struct Quick {
  fg::compile::Formula formula;
  fg::compile::Formula with_edges;
  std::vector<fg::prim::formula::Active> map;
  std::size_t asked = 0;
  std::size_t exact = 0;
  std::size_t exact_by_edges = 0;
  std::size_t side = 0;  // of the others, those that know the side
  std::size_t wrong = 0;
  std::size_t other_bits = 0;  // where leaving out the shapes that do not matter changes the value
  double most = 0.0;           // the largest bound of an exact answer

  explicit Quick(const fg::compile::Program& program) {
    std::string why;
    EXPECT_TRUE(fg::compile::make_formula(program, formula, why)) << why;
    with_edges = formula;
    fg::compile::make_edges(program, with_edges);
    if (formula.cell[0] > 0.0F) {
      map.resize(fg::prim::formula::kMapCells);
      for (std::uint32_t i = 0; i < map.size(); ++i) map[i] = map_cell(formula.view(), i);
    }
  }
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
};
```
<!-- context:end -->

## Connections
- [[dot-Quick()]] - `method` [EXTRACTED]
- [[dot-ask()_1]] - `method` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Formula_5]] - `references` [EXTRACTED]
- [[asked_4]] - `defines` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[exact_3]] - `defines` [EXTRACTED]
- [[exact_by_edges]] - `defines` [EXTRACTED]
- [[formula_6]] - `defines` [EXTRACTED]
- [[map_16]] - `defines` [EXTRACTED]
- [[most_1]] - `defines` [EXTRACTED]
- [[other_bits]] - `defines` [EXTRACTED]
- [[side_11]] - `defines` [EXTRACTED]
- [[size_t_24]] - `references` [EXTRACTED]
- [[vector_18]] - `references` [EXTRACTED]
- [[with_edges]] - `defines` [EXTRACTED]
- [[wrong_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_195