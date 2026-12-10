---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 279"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# .side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:169](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:169)

```cpp
  // ---------------------------------------------------------------------- 1. the surfaces
  Side side(Carrier c, double sign, std::uint32_t face, bool shows = true) {
    double turned = 1.0;
    for (std::uint32_t i = 0; i < carriers_.size(); ++i) {
      if (same(carriers_[i], c, turned)) return {i, sign * turned, face, shows};
    }
    carriers_.push_back(c);
    return {static_cast<std::uint32_t>(carriers_.size() - 1), sign, face, shows};
  }
```
<!-- context:end -->

## Connections
- [[dot-take_apart()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Side_2]] - `references` [EXTRACTED]
- [[same()_2]] - `calls` [INFERRED]
- [[uint32_t_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279