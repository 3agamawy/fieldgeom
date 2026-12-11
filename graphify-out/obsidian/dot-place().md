---
source_file: "src/api/simulator.h"
type: "code"
community: "Community 137"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_137
---

# .place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulator::place` · [src/api/simulator.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.h:48)

```cpp
  bool place(const Scene& scene, const Frame3& at, std::uint32_t what, std::vector<Stands>& all,
             std::string& why) const;
```
<!-- context:end -->

## Connections
- [[dot-exact()_1]] - `calls` [INFERRED]
- [[dot-simulate()_1]] - `calls` [INFERRED]
- [[DesignFaces]] - `references` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Scene_5]] - `references` [EXTRACTED]
- [[Simulator]] - `method` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[compose()_1]] - `calls` [INFERRED]
- [[frame_of()_1]] - `calls` [EXTRACTED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[string_82]] - `references` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]
- [[vector_91]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_137