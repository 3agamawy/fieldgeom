---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# .vector()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:219](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:219)

```cpp
  Vec3 vector(std::string_view name) {
    const std::vector<double> v = list(name);
    good_ = good_ && v.size() == 3;
    return good_ ? Vec3{v[0], v[1], v[2]} : Vec3{};
  }
```
<!-- context:end -->

## Connections
- [[Line]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243