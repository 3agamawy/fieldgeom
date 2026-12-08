---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 35"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# plain_field()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:65)

```cpp
// The value of the graph's min/max expression at p, in plain float64. `scale` is the product of
// the Scale factors above the node.
inline double plain_field(const Graph& g, NodeId id, Vec3 p, double scale = 1.0) {
  const Node& n = *g.find(id);
  if (is_primitive(n.kind)) {
    return scale * plain_value(static_cast<Shape>(n.kind), kernel_sizes(g, n), p);
  }
  const std::vector<NodeId> in = g.active_inputs(n);
  switch (n.kind) {
    case Kind::Transform:
      return plain_field(g, in[0], to_local(frame_of(g, n), p), scale);
    case Kind::Scale:
      return plain_field(g, in[0], p / g.value(n.args[0]), scale * g.value(n.args[0]));
    case Kind::Complement:
      return -plain_field(g, in[0], p, scale);
    case Kind::Offset:
      return plain_field(g, in[0], p, scale) - scale * g.value(n.args[0]);
    case Kind::Union:
    case Kind::Intersection:
    case Kind::Difference: {
      double v = plain_field(g, in[0], p, scale);
      for (std::size_t i = 1; i < in.size(); ++i) {
        const double w = plain_field(g, in[i], p, scale);
        v = n.kind == Kind::Union ? std::min(v, w)
                                  : std::max(v, n.kind == Kind::Difference ? -w : w);
      }
      return v;
    }
    default:
      return 0.0;
  }
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [INFERRED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[TEST()_30]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[ask_refused()]] - `calls` [INFERRED]
- [[changes_sign_near()]] - `calls` [EXTRACTED]
- [[frame_of()_2]] - `calls` [EXTRACTED]
- [[is_primitive()_2]] - `calls` [EXTRACTED]
- [[kernel_sizes()]] - `calls` [EXTRACTED]
- [[on_twin_surface()]] - `calls` [INFERRED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[plain_value()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_35