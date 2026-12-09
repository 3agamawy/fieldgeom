---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 353"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:17)

```cpp
  std::uint32_t add(const Vec3& p) {
    const auto [it, fresh] =
        seen_.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(mesh_.points.size()));
    if (fresh) mesh_.points.push_back(p);
    return it->second;
  }
```
<!-- context:end -->

## Connections
- [[Corners_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[uint32_t_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353