---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 246"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# floor_div()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:19](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:19)

```cpp
std::int32_t floor_div(std::int32_t v, std::int32_t by) {
  const std::int32_t q = v / by;
  return (v % by != 0 && (v < 0) != (by < 0)) ? q - 1 : q;
}
```
<!-- context:end -->

## Connections
- [[direct.cpp]] - `contains` [EXTRACTED]
- [[int32_t_2]] - `references` [EXTRACTED]
- [[occupancy()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246