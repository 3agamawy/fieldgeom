---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Memory::Impl::Kept::find` · in [[table.cpp]] · [src/boundary/table.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:46)

```cpp
    // Null: not known.
    T* find(const std::string& key) {
      const auto here = now.find(key);
      if (here != now.end()) return &here->second;
      const auto old = before.find(key);
      if (old == before.end()) return nullptr;
      T* const out = &(now[key] = std::move(old->second));
      before.erase(old);
      return out;
    }
```
<!-- context:end -->

## Connections
- [[dot-corner()]] - `calls` [EXTRACTED]
- [[Kept]] - `method` [EXTRACTED]
- [[string_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278