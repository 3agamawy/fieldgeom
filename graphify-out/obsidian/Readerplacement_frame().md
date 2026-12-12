---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Community 271"
location: "L548"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# Reader::placement_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placement_frame` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:548](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:548)

```cpp
// The frame of an item that places a component.
Reader::Placement Reader::placement_frame(Inst item, const Context& c, Frame3& out) {
  if (is(item, Ent::FUNCTIONALLY_DEFINED_TRANSFORMATION)) {
    diag(Severity::Warning, "step.unsupported_placement", item,
         label(item) + " places a component by a transformation operator, which is not read",
         std::string(kAtOrigin));
    reported(item);
    return Placement::Unsupported;
  }
  return frame(item, c, out) ? Placement::Ok : Placement::Failed;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-frame()]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()_1]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[Context_3]] - `references` [EXTRACTED]
- [[Context_4]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Placement_4]] - `references` [EXTRACTED]
- [[Placement_5]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271