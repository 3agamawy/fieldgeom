---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L409"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .sweep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:409](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:409)

```cpp
  // The solid a tool sweeps along its moves: the node names it by its hash, and `sweeps_`
  // supplies it.
  Slot sweep(const Node& n, const Context& ctx) {
    Leaf leaf;
    leaf.kind = LeafKind::Sweep;
    leaf.source = n.id;
    leaf.instance = instance_of(ctx.path);
    leaf.place.identity = ctx.identity;
    leaf.place.to_local = ctx.to_local;
    if (!finish_placement(leaf.place)) {
      error(n, "compile.placement",
            describe(n) +
                ": the transforms above it do not add up to a rotation, a move and a "
                "uniform scale",
            "The shape cannot be built.");
      return {};
    }
    const graph::ResourceId& id = n.resources[0];
    std::shared_ptr<const sweep::Swept> swept = sweeps_ ? sweeps_(id) : nullptr;
    if (swept == nullptr || swept->id() != id.hash) {
      error(n, "compile.resource",
            describe(n) + ": the swept solid it names (" + to_hex(id.hash).substr(0, 12) +
                "...) was not supplied",
            "The shape cannot be built.");
      return {};
    }
    const auto known = std::find(out_.sweeps.begin(), out_.sweeps.end(), swept);
    leaf.resource = static_cast<std::uint32_t>(known - out_.sweeps.begin());
    leaf.bounds = world_box(leaf.place, swept->bounds());
    if (known == out_.sweeps.end()) {
      out_.sweeps.push_back(std::move(swept));
    }
    return push(leaf);
  }
```
<!-- context:end -->

## Connections
- [[dot-bounds()]] - `calls` [INFERRED]
- [[dot-error()]] - `calls` [EXTRACTED]
- [[dot-id()_2]] - `calls` [INFERRED]
- [[dot-instance_of()]] - `calls` [EXTRACTED]
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[dot-push()_2]] - `calls` [EXTRACTED]
- [[dot-world_box()]] - `calls` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node_17]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]
- [[describe()_1]] - `calls` [EXTRACTED]
- [[finish_placement()]] - `calls` [EXTRACTED]
- [[to_hex()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_27