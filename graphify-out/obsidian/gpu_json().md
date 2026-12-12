---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L179"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# gpu_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:179](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:179)

```cpp
void gpu_json(JsonWriter& w, const api::GpuUse& use) {
  w.key("gpu").begin_object(true);
  w.key("used").flag(use.used);
  w.key("why").text(use.why);
  w.key("points").count(use.points);
  w.key("left").count(use.left);
  w.key("asking").number(use.asking);  // seconds the processor took for them
  // Why they were left, one reason each.
  const api::GpuUse::LeftBy& by = use.left_by;
  w.key("left_by").begin_object(true);
  for (const auto& [name, v] : {std::pair{"exact", by.exact}, std::pair{"failed", by.failed},
                                std::pair{"outside", by.outside}, std::pair{"no_list", by.no_list},
                                std::pair{"nothing", by.nothing}, std::pair{"dark", by.dark},
                                std::pair{"unknown", by.unknown}, std::pair{"box", by.box},
                                std::pair{"trim", by.trim}, std::pair{"side", by.side},
                                std::pair{"together", by.together}, std::pair{"wide", by.wide}}) {
    w.key(name).count(v);
  }
  w.end_object();
  w.key("groups").count(use.groups);
  w.key("needed").count(use.needed);  // left to the processor for memory: bytes, at least
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[3 (A). The page says what the GPU did]] - `references` [INFERRED]
- [[GpuUse_4]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[direct_pack()]] - `calls` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[slice_pack()]] - `calls` [EXTRACTED]
- [[surface_pack()]] - `calls` [EXTRACTED]
- [[witness_pack()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171