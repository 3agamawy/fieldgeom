---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L323"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::scan_items()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::scan_items` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:323](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:323)

```cpp
// Sorts the items of a representation: solids, mapped items, and what is not converted.
void Reader::scan_items(RepInfo& rep) {
  const bool shape = is(rep.inst, Ent::SHAPE_REPRESENTATION);
  const std::string in = " is an item of " + label(rep.inst);
  for (const Value& v : list(get(rep.inst, a_.rep_items))) {
    const Inst item = follow_item(rep.inst, a_.rep_items, v, "that item is missing from the shape");
    if (item == kNoInst) continue;
    if (is(item, Ent::MAPPED_ITEM)) {
      rep.mapped.push_back(item);
      continue;
    }
    std::string_view what;
    const Role r = role(item, &what);
    if (r == Role::Known && is(item, Ent::MANIFOLD_SOLID_BREP)) {
      rep.solids.push_back(item);
      continue;
    }
    if (!shape) continue;
    if (r == Role::Deferred || r == Role::Unsupported) {
      diag(Severity::Warning, "step.unsupported_content", item,
           label(item) + " (" + std::string(what) + ")" + in, "it is not converted");
      reported(item);
    } else if (r == Role::Unknown) {
      diag(Severity::Warning, "step.unknown_type", item,
           label(item) + ", of a type this reader does not know," + in, "it is not read");
      reported(item);
    } else if (r == Role::Known && is(item, Ent::TOPOLOGICAL_REPRESENTATION_ITEM)) {
      diag(Severity::Warning, "step.unsupported_content", item,
           label(item) + in + " without being part of a solid", "it is not converted");
      reported(item);
    }
    // Points, curves, surfaces and placements on their own are not shape: they are left alone.
  }
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[RepInfo]] - `references` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan