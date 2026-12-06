---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Diagnostic Record"
location: "L407"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# Reader::solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::solid` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:407](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:407)

```cpp
void Reader::solid(Inst s) {
  brep::Solid out;
  out.name = std::string(text(get(s, a_.item_name)));
  out.source = src(s);
  const Inst outer = follow(s, a_.outer, kNoSolid);
  if (outer == kNoInst) return;
  if (!shell(outer, false, out)) {
    unusable(s, a_.outer, outer, kNoSolid);
    return;
  }
  if (is(s, Ent::BREP_WITH_VOIDS)) {
    constexpr std::string_view effect =
        "the solid is kept with an empty shell in place of this cavity, so it is not closed";
    for (const Value& v : list(get(s, a_.voids))) {
      if (stopped()) break;
      const Inst vs = follow_item(s, a_.voids, v, effect);
      if (vs != kNoInst && shell(vs, true, out)) continue;
      // A cavity that cannot be read must not vanish: the solid would come out filled.
      brep::Shell empty;
      empty.is_void = true;
      if (vs != kNoInst) empty.source = src(vs);
      out.shells.push_back(std::move(empty));
    }
  }
  part_->model.solids.push_back(std::move(out));
  use(s);
}
```
<!-- context:end -->

## Connections
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-shell()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-text()_1]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Record