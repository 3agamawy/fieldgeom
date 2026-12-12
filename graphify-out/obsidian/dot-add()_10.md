---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L307"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:307](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:307)

```cpp
    void add(std::uint32_t vertex, const Vec3& x, const Vec3& normal, std::uint32_t name,
             std::uint32_t by) {
      std::vector<std::size_t>& here = at[vertex];
      auto same = std::find_if(here.begin(), here.end(),
                               [&](std::size_t i) { return norm(all[i].x - x) < brick::kSame; });
      if (same == here.end()) {
        here.push_back(all.size());
        all.push_back({x, normal, name, {}});
        same = here.end() - 1;
      }
      if (by != kNoIndex) {
        all[*same].by.push_back(by);
      }
    }
```
<!-- context:end -->

## Connections
- [[Points]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157