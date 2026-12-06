---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L168"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::bound()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::bound` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:168](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:168)

```cpp
// Reads one bound of a face into `face.loops`, in the direction that has the face on its left.
// `lost` counts what could not be read. Returns false when anything was lost.
bool Reader::bound(Inst b, Inst face_inst, bool flip, brep::Face& face, std::uint32_t& lost) {
  if (!is(b, Ent::FACE_BOUND)) {
    diag(
        Severity::Error, "step.unexpected_type", b,
        label(b) + " stands where a bound of face #" + std::to_string(id(face_inst)) + " is needed",
        std::string(kNoBound));
    reported(b);
    ++lost;
    return false;
  }
  const Inst loop = follow(b, a_.bound, kNoBound);
  if (loop == kNoInst) {
    ++lost;
    return false;
  }
  bool orientation = true;
  if (!flag(get(b, a_.bound_orientation), orientation)) {
    diag(Severity::Error, "step.invalid_instance", b,
         label(b) + " does not say which way round its loop runs", std::string(kNoBound));
    reported(b);
    ++lost;
    return false;
  }
  brep::Loop out;
  if (is(loop, Ent::VERTEX_LOOP)) {
    const Inst v = follow(loop, a_.loop_vertex, kNoBound);
    const std::uint32_t index = v == kNoInst ? kFailed : vertex(v);
    if (index == kFailed) {
      reported(loop);
      reported(b);
      ++lost;
      return false;
    }
    out.vertex = index;
    use(loop);
    use(b);
    face.loops.push_back(std::move(out));
    return true;
  }
  if (!is(loop, Ent::EDGE_LOOP)) {
    const bool polygon = is(loop, Ent::POLY_LOOP);
    diag(polygon ? Severity::Warning : Severity::Error,
         polygon ? "step.unsupported_loop" : "step.unexpected_type", loop,
         label(loop) + (polygon ? " is a loop given as a polygon, which is not read"
                                : " stands where a loop of edges is needed"),
         std::string(kNoBound));
    reported(loop);
    reported(b);
    ++lost;
    return false;
  }
  const auto edges = list(get(loop, a_.edge_list));
  if (edges.empty()) {
    diag(Severity::Error, "step.invalid_instance", loop, label(loop) + " has no edges",
         std::string(kNoBound));
    reported(loop);
    reported(b);
    ++lost;
    return false;
  }
  std::uint32_t lost_here = 0;
  out.coedges.reserve(edges.size());
  for (const Value& v : edges) {
    if (stopped()) {
      ++lost_here;
      break;
    }
    const Inst oe = follow_item(loop, a_.edge_list, v, kNoBound);
    if (oe == kNoInst) {
      ++lost_here;
      continue;
    }
    if (!is(oe, Ent::ORIENTED_EDGE)) {
      diag(Severity::Error, "step.unexpected_type", oe,
           label(oe) + " stands where an oriented edge is needed", std::string(kNoBound));
      reported(oe);
      ++lost_here;
      continue;
```
*… 40 more lines: [src/step/reader_topology.cpp:166-285](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:166)*
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-edge()]] - `calls` [EXTRACTED]
- [[dot-flag()_1]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[dot-vertex()]] - `calls` [EXTRACTED]
- [[Face]] - `references` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan