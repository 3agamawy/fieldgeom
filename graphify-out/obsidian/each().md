---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 241"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# each()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:39)

```cpp
template <class Step>
GpuUse::LeftBy& each(GpuUse::LeftBy& a, const GpuUse::LeftBy& b, Step step) {
  for (auto field : {&GpuUse::LeftBy::exact, &GpuUse::LeftBy::failed, &GpuUse::LeftBy::outside,
                     &GpuUse::LeftBy::no_list, &GpuUse::LeftBy::nothing, &GpuUse::LeftBy::dark,
                     &GpuUse::LeftBy::unknown, &GpuUse::LeftBy::box, &GpuUse::LeftBy::trim,
                     &GpuUse::LeftBy::side, &GpuUse::LeftBy::together, &GpuUse::LeftBy::wide}) {
    a.*field = step(a.*field, b.*field);
  }
  return a;
}
```
<!-- context:end -->

## Connections
- [[GpuUseLeftByoperator+=()]] - `calls` [EXTRACTED]
- [[LeftBy]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241