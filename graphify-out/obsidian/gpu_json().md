---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# gpu_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:141)

```cpp
void gpu_json(JsonWriter& w, const api::GpuUse& use) {
  w.key("gpu").begin_object(true);
  w.key("used").flag(use.used);
  w.key("why").text(use.why);
  w.key("points").count(use.points);
  w.key("left").count(use.left);
  w.key("groups").count(use.groups);
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[3 (A). The page says what the GPU did]] - `references` [INFERRED]
- [[GpuUse_2]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[slice_pack()]] - `calls` [EXTRACTED]
- [[surface_pack()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171