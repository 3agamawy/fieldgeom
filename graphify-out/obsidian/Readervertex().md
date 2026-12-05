---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Assembly Reader"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# Reader::vertex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::vertex` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:21)

```cpp
std::uint32_t Reader::vertex(Inst v) {
  if (std::uint32_t known = 0; built(v, 'v', known)) return known;
  std::uint32_t result = kFailed;
  if (!is(v, Ent::VERTEX_POINT)) {
    diag(Severity::Error, "step.unexpected_type", v,
         label(v) + " stands where a vertex with a point is needed", std::string(kNoVertex));
    reported(v);
  } else {
    const Inst p = follow(v, a_.vertex_geometry, kNoVertex);
    brep::Vertex out;
    if (p == kNoInst) {
      // reported by follow()
    } else if (!point3(p, *ctx_, out.point)) {
      unusable(v, a_.vertex_geometry, p, kNoVertex);
    } else {
      out.source = src(v);
      part_->model.vertices.push_back(out);
      result = static_cast<std::uint32_t>(part_->model.vertices.size() - 1);
      use(v);
    }
  }
  remember(v, 'v', result);
  return result;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-point3()]] - `calls` [EXTRACTED]
- [[dot-remember()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader