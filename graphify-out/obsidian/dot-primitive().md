---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L318"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .primitive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:318](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:318)

```cpp
  Slot primitive(const Node& n, const Context& ctx) {
    Leaf leaf;
    leaf.kind = static_cast<LeafKind>(n.kind);
    leaf.source = n.id;
    leaf.instance = instance_of(ctx.path);
    leaf.place.identity = ctx.identity;
    leaf.place.to_local = ctx.to_local;
    const bool sized = sizes(n, leaf.params);
    if (!finish_placement(leaf.place)) {
      error(n, "compile.placement",
            describe(n) +
                ": the transforms above it do not add up to a rotation, a move and a "
                "uniform scale",
            "The shape cannot be built.");
      return {};
    }
    if (!sized) {
      return {};
    }
    const Box3 own = prim::bounds(shape_of(leaf.kind), leaf.params);
    leaf.bounds = Box3::everything();
    if (own.is_finite()) {
      for (int corner = 0; corner < 8; ++corner) {
        const Vec3 q{(corner & 1) != 0 ? own.hi.x : own.lo.x,
                     (corner & 2) != 0 ? own.hi.y : own.lo.y,
                     (corner & 4) != 0 ? own.hi.z : own.lo.z};
        const Box3 at = to_world(leaf.place, IVec3(q)).box();
        leaf.bounds = corner == 0 ? at : hull(leaf.bounds, at);
      }
    }
    out_.leaves.push_back(leaf);
    out_.tape.push_back(
        {Op::Leaf, static_cast<std::uint32_t>(out_.leaves.size() - 1), 0, Interval(0.0)});
    return {static_cast<std::uint32_t>(out_.tape.size() - 1), leaf.bounds};
  }
```
<!-- context:end -->

## Connections
- [[dot-error()]] - `calls` [EXTRACTED]
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[dot-instance_of()]] - `calls` [EXTRACTED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[dot-sizes()]] - `calls` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[describe()_1]] - `calls` [EXTRACTED]
- [[finish_placement()]] - `calls` [EXTRACTED]
- [[shape_of()]] - `calls` [EXTRACTED]
- [[to_world()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27