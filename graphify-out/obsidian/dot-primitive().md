---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L319"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .primitive()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:319](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:319)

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
    leaf.bounds = world_box(leaf.place, prim::bounds(shape_of(leaf.kind), leaf.params));
    return push(leaf);
  }
```
<!-- context:end -->

## Connections
- [[dot-error()]] - `calls` [EXTRACTED]
- [[dot-instance_of()]] - `calls` [EXTRACTED]
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[dot-push()_1]] - `calls` [EXTRACTED]
- [[dot-sizes()]] - `calls` [EXTRACTED]
- [[dot-world_box()]] - `calls` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[describe()_2]] - `calls` [EXTRACTED]
- [[finish_placement()]] - `calls` [EXTRACTED]
- [[shape_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers