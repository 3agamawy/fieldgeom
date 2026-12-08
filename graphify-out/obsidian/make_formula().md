---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 25"
location: "L500"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# make_formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:500](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:500)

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
  return Maker(program, out, why)
      .add(static_cast<std::uint32_t>(program.tape.size() - 1), false, 0, 0);
}
```
<!-- context:end -->

## Connections
- [[dot-Maker()]] - `calls` [EXTRACTED]
- [[Formula_8]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25