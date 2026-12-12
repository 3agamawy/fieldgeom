---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L507"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# make_formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:507](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:507)

```cpp
bool make_formula(const Program& program, Formula& out, std::string& why) {
  out = {};
  if (program.tape.empty()) {
    why = "there is nothing in it";
    return false;
  }
  for (const Leaf& leaf : program.leaves) {
    if (leaf.kind > LeafKind::Torus) {
      why = "it holds a solid from a file";
      return false;
    }
  }
  const Vec3 mid = 0.5 * (program.bounds.lo + program.bounds.hi);
  if (std::isfinite(mid.x) && std::isfinite(mid.y) && std::isfinite(mid.z)) {
    out.centre[0] = mid.x;
    out.centre[1] = mid.y;
    out.centre[2] = mid.z;
  }
  if (!Maker(program, out, why)
           .add(static_cast<std::uint32_t>(program.tape.size() - 1), false, 0, 0)) {
    return false;
  }
  out.grown = std::ranges::any_of(out.steps, [](const f::Step& s) { return s.op == f::kOffset; });
  const Vec3 half = 0.5 * (program.bounds.hi - program.bounds.lo);
  const double most = std::max({half.x, half.y, half.z});
  if (std::isfinite(most) && most > 0.0 && !out.grown && out.steps.size() <= f::kMostActive) {
    for (int i = 0; i < 3; ++i) {
      const double own = i == 0 ? half.x : (i == 1 ? half.y : half.z);
      out.cell[i] = static_cast<float>(std::max(1.001 * own, 0.4 * most) / 5.0);
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-Maker()]] - `calls` [EXTRACTED]
- [[Formula_11]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[string_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342