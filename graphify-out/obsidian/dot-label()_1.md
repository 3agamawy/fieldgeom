---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:141)

```cpp
  // The face a sample names, for a triangle: its own, unless the other one runs smoothly into it.
  std::uint32_t label(const eval::Sample& s, std::uint32_t t) {
    const auto it = index_.find(key(s.patch));
    if (it == index_.end() || it->second == own(t)) return own(t);
    const double length = norm(s.gradient);
    double alike = -1.0;
    for (std::uint32_t k = 0; k < 3; ++k) {
      alike = std::max(alike, dot(s_.normals[s_.triangles[3 * t + k]], s.gradient));
    }
    return alike > kSmooth * length && length > 0.0 ? it->second : own(t);
  }
```
<!-- context:end -->

## Connections
- [[dot-key()_2]] - `calls` [EXTRACTED]
- [[dot-own()]] - `calls` [EXTRACTED]
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[Sample_11]] - `references` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145