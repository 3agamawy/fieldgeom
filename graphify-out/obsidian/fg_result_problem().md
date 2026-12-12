---
source_file: "python/native.cpp"
type: "code"
community: "Community 85"
location: "L300"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_85
---

# fg_result_problem()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[native.cpp]] · [python/native.cpp:300](vscode://file/C:/Users/3agamawy/fieldgeom/python/native.cpp:300)

```cpp
FG_OUT void fg_result_problem(void* result, std::uint32_t version, char* text, int room) {
  const api::SimulationResult& r = *static_cast<api::SimulationResult*>(result);
  Text{text, room}.say(version < r.problems.size() ? r.problems[version] : "");
}
```
<!-- context:end -->

## Connections
- [[FG_OUT]] - `references` [EXTRACTED]
- [[native.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_111]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_85