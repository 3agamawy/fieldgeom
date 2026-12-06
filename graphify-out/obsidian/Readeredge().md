---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Geometry Reader"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# Reader::edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::edge` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:129](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:129)

```cpp
std::uint32_t Reader::edge(Inst e) {
  if (std::uint32_t known = 0; built(e, 'e', known)) return known;
  std::uint32_t result = kFailed;
  if (!is(e, Ent::EDGE_CURVE)) {
    diag(Severity::Error, "step.unexpected_type", e,
         label(e) + " stands where an edge with a curve is needed", std::string(kNoEdge));
    reported(e);
  } else {
    const Inst start = follow(e, a_.edge_start, kNoEdge);
    const Inst end = start == kNoInst ? kNoInst : follow(e, a_.edge_end, kNoEdge);
    if (end != kNoInst) {
      brep::Edge out;
      out.v0 = vertex(start);
      out.v1 = out.v0 == kFailed ? kFailed : vertex(end);
      if (out.v0 == kFailed) {
        unusable(e, a_.edge_start, start, kNoEdge);
      } else if (out.v1 == kFailed) {
        unusable(e, a_.edge_end, end, kNoEdge);
      } else if (!flag(get(e, a_.edge_same_sense), out.same_sense)) {
        diag(Severity::Error, "step.invalid_instance", e,
             label(e) + " does not say whether it runs along its curve or against it",
             std::string(kNoEdge));
        reported(e);
      } else {
        out.source = src(e);
        out.curve = curve(e);
        set_range(out, e);
        part_->model.edges.push_back(out);
        result = static_cast<std::uint32_t>(part_->model.edges.size() - 1);
        use(e);
      }
    }
  }
  remember(e, 'e', result);
  return result;
}
```
<!-- context:end -->

## Connections
- [[dot-curve()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-flag()_1]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-remember()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-set_range()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[dot-vertex()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Geometry_Reader