---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# .meeting()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:346](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:346)

```cpp
  void meeting(const Carrier& a, const Carrier& b, const Box3& where, std::vector<Curve>& found) {
    if (memory_ == nullptr) {
      meet(a, b, where, found);
      return;
    }
    std::string key;
    add(key, a);
    add(key, b);
    add(key, where.lo);
    add(key, where.hi);
    if (const std::vector<Curve>* const known = memory_->meets.find(key)) {
      found = *known;
      return;
    }
    meet(a, b, where, found);
    memory_->meets.now.emplace(std::move(key), found);
  }
```
<!-- context:end -->

## Connections
- [[dot-curves()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_14]] - `references` [EXTRACTED]
- [[add()_1]] - `calls` [EXTRACTED]
- [[meet()_1]] - `calls` [INFERRED]
- [[vector_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278