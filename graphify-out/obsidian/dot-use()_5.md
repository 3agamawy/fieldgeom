---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L334"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .use()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:334](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:334)

```cpp
  std::uint32_t use(std::uint32_t curve, const Vec3& n, std::uint32_t name) {
    brick::UseT<double> u{};
    u.n = flat(n);
    u.curve = curve;
    u.name = name;
    t_.uses.push_back(u);
    return static_cast<std::uint32_t>(t_.uses.size() - 1);
  }
```
<!-- context:end -->

## Connections
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-edge_entries()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[dot-freeform()]] - `calls` [EXTRACTED]
- [[dot-tip()]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Point_1]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[flat()]] - `calls` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157