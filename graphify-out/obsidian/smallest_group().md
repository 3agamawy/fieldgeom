---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L271"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# smallest_group()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:271](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:271)

```cpp
// Puts the pointers that `key` cannot tell apart together and returns the smallest group. Equally
// small: the one with the largest key. Short ones do not count, because a short pointer gives a
// direction badly. What is short comes down until there is a group.
template <class KeyOf, class SizeOf>
std::vector<Vec3> smallest_group(const Own& own, const KeyOf& key, const SizeOf& size) {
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
- [[Own]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[own_frame()]] - `calls` [EXTRACTED]
- [[vector_54]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41