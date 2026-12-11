---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L340"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:340](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:340)

```cpp
// The design on the GPU: by its table in an engine of its own, or by its formula in `formulas`.
fg::gpu::BrickEngine* load(const Case& c, bool table, fg::gpu::BrickEngine& formulas,
                           std::unique_ptr<fg::gpu::BrickEngine>& own, std::string& why) {
  own = nullptr;  // the room first
  if (table) {
    own = on_gpu(c.table, why);
    return own.get();
  }
  const fg::prim::formula::View view = c.formula.view();
  return formulas.designs(std::span(&view, 1), why) ? &formulas : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-designs()]] - `calls` [INFERRED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[on_gpu()]] - `calls` [EXTRACTED]
- [[string_103]] - `references` [EXTRACTED]
- [[unique_ptr_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69