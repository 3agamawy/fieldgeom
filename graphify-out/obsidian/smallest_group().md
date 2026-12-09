---
source_file: "src/core/own_frame.cpp"
type: "code"
community: "Community 154"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# smallest_group()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[own_frame.cpp]] · [src/core/own_frame.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/own_frame.cpp:23)

```cpp
// Puts the pointers that `key` cannot tell apart together and returns the smallest group. Equally
// small: the one with the largest key. Short ones do not count, because a short pointer gives a
// direction badly. What is short comes down until there is a group.
template <class KeyOf, class SizeOf>
std::vector<Vec3> smallest_group(const OwnVectors& own, const KeyOf& key, const SizeOf& size) {
  for (const double limit :
       {0.19371 * own.reach, 0.019371 * own.reach, 0.0019371 * own.reach, kStep}) {
    std::map<Key, std::vector<Vec3>> groups;
    for (const Pointer& p : own.pointers) {
      if (size(p.v) >= limit) groups[key(p)].push_back(p.v);
    }
    const std::vector<Vec3>* best = nullptr;
    for (const auto& [k, group] : groups) {
      if (best == nullptr || group.size() <= best->size()) best = &group;
    }
    if (best != nullptr) return *best;
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[OwnVectors]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[own_frame()]] - `calls` [EXTRACTED]
- [[own_frame.cpp]] - `contains` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154