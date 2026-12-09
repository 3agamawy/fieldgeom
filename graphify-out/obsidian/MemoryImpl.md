---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# Memory::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Memory::Impl` · in [[table.cpp]] · [src/boundary/table.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:35)

```cpp
// The answers of functions that depend on nothing but the numbers in the key. One that the last
// call did not need is forgotten.
struct Memory::Impl {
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
  std::mutex mutex;
  Kept<std::vector<Curve>> meets;                                  // by two surfaces and a box
  Kept<std::unordered_map<std::string, std::vector<Split>>> cuts;  // by a curve, then a surface
};
```
<!-- context:end -->

## Connections
- [[Curve_10]] - `references` [EXTRACTED]
- [[Kept]] - `contains` [EXTRACTED]
- [[Split]] - `references` [EXTRACTED]
- [[cuts_1]] - `defines` [EXTRACTED]
- [[meets]] - `defines` [EXTRACTED]
- [[mutex_11]] - `defines` [EXTRACTED]
- [[mutex_4]] - `references` [EXTRACTED]
- [[string_63]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]
- [[unordered_map_3]] - `references` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278