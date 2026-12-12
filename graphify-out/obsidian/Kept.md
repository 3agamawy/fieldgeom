---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 298"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_298
---

# Kept

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Memory::Impl::Kept` · in [[table.cpp]] · [src/boundary/table.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:37)

```cpp
  template <class T>
  struct Kept {
    std::unordered_map<std::string, T> now;
    std::unordered_map<std::string, T> before;

    void next() {
      before = std::move(now);
      now.clear();
    }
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
  };
```
<!-- context:end -->

## Connections
- [[dot-find()_8]] - `method` [EXTRACTED]
- [[dot-next()]] - `method` [EXTRACTED]
- [[MemoryImpl]] - `contains` [EXTRACTED]
- [[before_2]] - `defines` [EXTRACTED]
- [[now_1]] - `defines` [EXTRACTED]
- [[string_82]] - `references` [EXTRACTED]
- [[unordered_map_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_298