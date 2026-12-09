---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:44)

```cpp
struct Builder {
  const Graph& g;
  std::size_t pieces = 0;
  bool too_many = false;
  std::size_t solids = 0;

  Term build(NodeId id, const Frame3& at, double scale, int depth) {
    Term t;
    const Node* n = g.find(id);
    if (n == nullptr || ++pieces > kMaxFingerprintPieces || depth > kMaxDepth) too_many = true;
    if (too_many) return t;
    t.kind = n->kind;
    t.at = at;
    std::array<double, 4> v{};
    for (std::size_t i = 0; i < std::min(n->args.size(), v.size()); ++i) v[i] = g.value(n->args[i]);
    const std::vector<NodeId> inputs = g.active_inputs(*n);
    const auto all = [&](Op op) {
      t.op = op;
      for (const NodeId i : inputs) t.in.push_back(build(i, at, scale, depth + 1));
    };
    switch (n->kind) {
      case Kind::Transform:
        t = build(inputs[0], inside(at, scale, frame_of(g, *n)), scale, depth + 1);
        break;
      case Kind::Scale:
        t = build(inputs[0], at, scale * v[0], depth + 1);
        break;
      case Kind::Union:
        all(Op::Min);
        break;
      case Kind::Intersection:
        all(Op::Max);
        break;
      case Kind::Difference:
        all(Op::Max);
        for (std::size_t i = 1; i < t.in.size(); ++i) {
          Term out;
          out.op = Op::Negate;
          out.in.push_back(std::move(t.in[i]));
          t.in[i] = std::move(out);
        }
        break;
      case Kind::Complement:
        all(Op::Negate);
        break;
      case Kind::Offset:
        all(Op::Grow);
        t.by = scale * v[0];
        break;
      case Kind::Plane: {
        const Vec3 normal = turned(at, {v[0], v[1], v[2]});
        t.at.z = normal / norm(normal);
        t.at.origin = at.origin + (scale * v[3] / norm(normal)) * t.at.z;
        break;
      }
      case Kind::FaceSet:
        ++solids;
        if (!n->resources.empty()) t.solid = n->resources[0];
        t.size[0] = scale;
        break;
      default:
        for (std::size_t i = 0; i < t.size.size(); ++i) t.size[i] = 0.5 * scale * v[i];
    }
    if (!n->name.empty()) t.name = n->name;
    return t;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-build()_3]] - `method` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[pieces_1]] - `defines` [EXTRACTED]
- [[size_t_26]] - `references` [EXTRACTED]
- [[solids_6]] - `defines` [EXTRACTED]
- [[too_many]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224