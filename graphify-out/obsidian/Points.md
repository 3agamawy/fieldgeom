---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L303"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# Points

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:303](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:303)

```cpp
  struct Points {
    std::vector<Point> all;
    std::unordered_map<std::uint32_t, std::vector<std::size_t>> at;  // by vertex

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
  };
```
<!-- context:end -->

## Connections
- [[dot-add()_7]] - `method` [EXTRACTED]
- [[dot-edge_entries()]] - `references` [EXTRACTED]
- [[Filler]] - `contains` [EXTRACTED]
- [[Point_1]] - `references` [EXTRACTED]
- [[all_1]] - `defines` [EXTRACTED]
- [[at_10]] - `defines` [EXTRACTED]
- [[size_t_45]] - `references` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[unordered_map_2]] - `references` [EXTRACTED]
- [[vector_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157