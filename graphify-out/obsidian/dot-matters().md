---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L262"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .matters()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:262](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:262)

```cpp
  // Can the surface matter at p? Only where one of its pieces is.
  bool matters(std::uint32_t carrier, const Vec3& p, double near) const {
    return std::any_of(users_[carrier].begin(), users_[carrier].end(),
                       [&](std::uint32_t i) { return holds(grown(pieces_[i].box, near), p); });
  }
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [EXTRACTED]
- [[dot-stretch()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[grown()_2]] - `calls` [EXTRACTED]
- [[holds()_1]] - `calls` [EXTRACTED]
- [[uint32_t_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20