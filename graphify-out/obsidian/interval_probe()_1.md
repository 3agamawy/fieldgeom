---
source_file: "src/gpu/brick_engine_none.cpp"
type: "code"
community: "Community 202"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# interval_probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine_none.cpp]] · [src/gpu/brick_engine_none.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine_none.cpp:31)

```cpp
bool interval_probe(IntervalOp, std::span<const Bounds<float>>, std::span<const Bounds<float>>,
                    std::span<Bounds<float>>, std::string& why, int) {
  why = "built without the CUDA toolkit";
  return false;
}
```
<!-- context:end -->

## Connections
- [[Bounds]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[brick_engine_none.cpp]] - `contains` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202