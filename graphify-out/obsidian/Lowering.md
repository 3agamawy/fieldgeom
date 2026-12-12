---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# Lowering

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:141)

```cpp
class Lowering {
 public:
  Lowering(const Graph& g, const Resources& resources, const Sweeps& sweeps, Program& out,
           std::vector<Diagnostic>& d)
      : g_(g), resources_(resources), sweeps_(sweeps), out_(out), diagnostics_(d) {
    out_.instances.push_back({});
    instance_index_.emplace(std::vector<NodeId>{}, 0U);
  }

  // The placements of an earlier compile keep their numbers: new ones are numbered after them.
  void keep(std::span<const InstanceInfo> placements) {
    for (const InstanceInfo& known : placements) instance_of(known.path);
  }

  Slot lower(NodeId id, const Context& ctx) {
    const Node& n = *g_.find(id);
    switch (n.kind) {
      case Kind::Plane:
      case Kind::Sphere:
      case Kind::Box:
      case Kind::Cylinder:
      case Kind::Capsule:
      case Kind::Cone:
      case Kind::Torus:
        return primitive(n, ctx);
      case Kind::FaceSet:
        return face_set(n, ctx);
      case Kind::Transform: {
        Context inner = ctx;
        inner.identity = false;
        inner.path.push_back(id);
        IAffine step;
        if (!transform_of(n, step)) {
          return lower(n.inputs[0], inner);
        }
        inner.to_local = then(ctx.to_local, step);
        return lower(n.inputs[0], inner);
      }
      case Kind::Scale: {
        const double s = g_.value(n.args[0]);
        Context inner = ctx;
        inner.identity = false;
        inner.path.push_back(id);
        inner.to_local = then_divide(ctx.to_local, s);
        inner.scale = ctx.scale * Interval(s);
        return lower(n.inputs[0], inner);
      }
      case Kind::Union:
      case Kind::Intersection:
      case Kind::Difference: {
        const std::vector<NodeId> in = g_.active_inputs(n);
        Slot acc = lower(in[0], ctx);
        for (std::size_t i = 1; i < in.size(); ++i) {
          Slot next = lower(in[i], ctx);
          if (n.kind == Kind::Difference) {
            next = negate(next);
          }
          acc = n.kind == Kind::Union ? emit(Op::Min, acc, next, hull(acc.box, next.box))
                                      : emit(Op::Max, acc, next, intersection(acc.box, next.box));
        }
        return acc;
      }
      case Kind::Complement:
        return negate(lower(n.inputs[0], ctx));
      case Kind::Offset: {
        const Slot a = lower(n.inputs[0], ctx);
        const double r = g_.value(n.args[0]);
        if (r == 0.0) {
          return a;
        }
        const Interval world = Interval(r) * ctx.scale;
        Box3 box = a.box;
        if (r > 0.0) {
          box = inflate(IVec3(a.box), world.hi()).box();
        }
        out_.tape.push_back({Op::Offset, a.at, 0, world});
        return {static_cast<std::uint32_t>(out_.tape.size() - 1), box};
      }
      case Kind::Sweep:
        return sweep(n, ctx);
```
*… 249 more lines: [src/compile/compile.cpp:141-469](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:141)*
<!-- context:end -->

## Connections
- [[dot-Lowering()]] - `method` [EXTRACTED]
- [[dot-emit()]] - `method` [EXTRACTED]
- [[dot-error()]] - `method` [EXTRACTED]
- [[dot-face_set()]] - `method` [EXTRACTED]
- [[dot-instance_of()]] - `method` [EXTRACTED]
- [[dot-keep()_1]] - `method` [EXTRACTED]
- [[dot-lower()]] - `method` [EXTRACTED]
- [[dot-negate()]] - `method` [EXTRACTED]
- [[dot-primitive()]] - `method` [EXTRACTED]
- [[dot-push()_2]] - `method` [EXTRACTED]
- [[dot-sizes()]] - `method` [EXTRACTED]
- [[dot-sweep()]] - `method` [EXTRACTED]
- [[dot-transform_of()]] - `method` [EXTRACTED]
- [[dot-world_box()]] - `method` [EXTRACTED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[Sweeps_1]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[instance_index_]] - `defines` [EXTRACTED]
- [[map_8]] - `references` [EXTRACTED]
- [[uint32_t_59]] - `references` [EXTRACTED]
- [[vector_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27