---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L265"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .instance_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:265](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:265)

```cpp
  std::uint32_t instance_of(const std::vector<NodeId>& path) {
    const InstanceInfo wanted{path};
    const auto it = std::find(out_.instances.begin(), out_.instances.end(), wanted);
    if (it != out_.instances.end()) {
      return static_cast<std::uint32_t>(it - out_.instances.begin());
    }
    out_.instances.push_back(wanted);
    return static_cast<std::uint32_t>(out_.instances.size() - 1);
  }
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers