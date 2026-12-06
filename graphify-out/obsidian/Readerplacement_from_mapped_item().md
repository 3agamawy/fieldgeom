---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L628"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Reader::placement_from_mapped_item()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::placement_from_mapped_item` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:628](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:628)

```cpp
bool Reader::placement_from_mapped_item(const Mapped& m, Transform& t) {
  const Inst target_item = follow(m.item, a_.mapping_target, kAtOrigin);
  if (target_item == kNoInst) return false;
  Frame3 origin;
  Frame3 target_frame;
  const Placement po = placement_frame(m.origin, context_of(m.mapped_rep), origin);
  if (po != Placement::Ok) {
    if (po == Placement::Failed) unusable(m.item, a_.mapping_source, m.map, kAtOrigin);
    return false;
  }
  const Placement pt = placement_frame(target_item, context_of(m.rep), target_frame);
  if (pt != Placement::Ok) {
    if (pt == Placement::Failed) unusable(m.item, a_.mapping_target, target_item, kAtOrigin);
    return false;
  }
  t = compose(target_frame, inverse(origin));
  use(m.item);
  use(m.map);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-context_of()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-placement_frame()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Mapped]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Transform_3]] - `references` [EXTRACTED]
- [[compose()_1]] - `calls` [INFERRED]
- [[inverse()_1]] - `calls` [INFERRED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity