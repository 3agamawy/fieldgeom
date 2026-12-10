---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 330"
location: "L305"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# random_tree()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:305](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:305)

```cpp
// A random tree of Booleans over random parts. Only graphs that validate are returned.
inline NodeId random_tree(Graph& g, std::mt19937_64& rng, int depth, const SceneOptions& options) {
  if (depth == 0 || rng() % 4 == 0) {
    return random_part(g, rng, options);
  }
  static constexpr Kind kOps[] = {Kind::Union, Kind::Intersection, Kind::Difference};
  const Kind op = kOps[rng() % 3];
  std::vector<NodeId> in{random_tree(g, rng, depth - 1, options),
                         random_tree(g, rng, depth - 1, options)};
  if (rng() % 4 == 0) {
    in.push_back(random_tree(g, rng, depth - 1, options));
  }
  NodeId id = g.add(op, in, std::span<const graph::Scalar>());
  if (options.complements && rng() % 6 == 0) {
    id = g.add(Kind::Complement, {id}, {});
  }
  if (options.offsets && rng() % 3 == 0) {
    const double r = between(rng, 0.1, 0.4) * (rng() % 2 == 0 ? 1.0 : -1.0);
    const NodeId moved = g.add(Kind::Offset, {id}, {r});
    if (g.validate(moved).empty()) {
      id = moved;
    }
  }
  return id;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[SceneOptions]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[mt19937_64_10]] - `references` [EXTRACTED]
- [[random_part()]] - `calls` [EXTRACTED]
- [[random_scene()]] - `calls` [EXTRACTED]
- [[random_tree()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330