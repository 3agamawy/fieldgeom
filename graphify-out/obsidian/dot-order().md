---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .order()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:112](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:112)

```cpp
  // The components under the roots, every one after the components it uses. Done with a stack
  // of its own, so that a deep assembly cannot overflow the call stack. An importer promises an
  // assembly without cycles. Should one arrive all the same, the use that closes it is left out
  // and reported (scene.bad_occurrence).
  void order() {
    const std::vector<io::Component>& all = s_.import.assembly.components;
    std::vector<std::uint8_t> state(all.size(), 0);  // 0 new, 1 open, 2 done
    rank_.assign(all.size(), kNoComponent);
    std::vector<std::pair<std::uint32_t, std::size_t>> stack;
    for (const std::uint32_t root : s_.import.assembly.roots) {
      if (root >= all.size() || state[root] != 0) continue;
      state[root] = 1;
      stack.emplace_back(root, 0);
      while (!stack.empty()) {
        const std::uint32_t c = stack.back().first;
        const std::size_t k = stack.back().second;
        if (k == all[c].children.size()) {
          state[c] = 2;
          rank_[c] = static_cast<std::uint32_t>(order_.size());
          order_.push_back(c);
          stack.pop_back();
          continue;
        }
        ++stack.back().second;
        const std::uint32_t child = all[c].children[k].component;
        if (child < all.size() && state[child] == 0) {
          state[child] = 1;
          stack.emplace_back(child, 0);
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data