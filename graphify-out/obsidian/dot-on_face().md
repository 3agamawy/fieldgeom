---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L817"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .on_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:817](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:817)

```cpp
  bool on_face(const std::vector<Side>& group, const Side& s, const Vec3& p) const {
    return std::all_of(group.begin(), group.end(), [&](const Side& o) {
      return o.carrier == s.carrier || o.sign * value(carriers_[o.carrier], p) < 1e-9;
    });
  }
```
<!-- context:end -->

## Connections
- [[dot-hold_against_the_formula()]] - `calls` [EXTRACTED]
- [[dot-origin()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Side_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[value()_1]] - `calls` [INFERRED]
- [[vector_86]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20