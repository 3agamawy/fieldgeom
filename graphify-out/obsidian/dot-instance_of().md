---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L278"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .instance_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:278](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:278)

```cpp
  // The same numbers as a search of the list from its start would give, without the search: an
  // assembly of very many occurrences would spend its time there.
  std::uint32_t instance_of(const std::vector<NodeId>& path) {
    const auto [at, fresh] =
        instance_index_.try_emplace(path, static_cast<std::uint32_t>(out_.instances.size()));
    if (fresh) {
      out_.instances.push_back(InstanceInfo{path});
    }
    return at->second;
  }
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-keep()_1]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[dot-sweep()]] - `calls` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[uint32_t_59]] - `references` [EXTRACTED]
- [[vector_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27