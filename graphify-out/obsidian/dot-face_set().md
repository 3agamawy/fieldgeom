---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L355"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .face_set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:355](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:355)

```cpp
  // An imported solid: the node names it by its content hash, and `resources_` supplies it.
  Slot face_set(const Node& n, const Context& ctx) {
    Leaf leaf;
    leaf.kind = LeafKind::FaceSet;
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
    const std::string name = to_hex(id.hash).substr(0, 12);
    std::shared_ptr<const brep::FaceSet> set = resources_ ? resources_(id) : nullptr;
    if (set == nullptr) {
      error(n, "compile.resource",
            describe(n) + ": the imported solid it names (" + name + "...) was not supplied",
            "The shape cannot be built. Import the file the solid came from again.");
      return {};
    }
    const brep::FaceSetInfo& info = set->info();
    if (info.id != id.hash) {
      error(n, "compile.resource",
            describe(n) + ": the solid supplied for " + name + "... is another one (" +
                to_hex(info.id).substr(0, 12) + "...)",
            "The shape cannot be built.");
      return {};
    }
    if (g_.value(n.args[0]) != 0.0 &&
        (info.bound_only != 0 || info.unbounded != 0 || !info.closed || info.crossing)) {
      error(n, "compile.face_set",
            describe(n) + ": it is stated to be exact, but " +
                (!info.closed    ? std::string("its solid is not closed")
                 : info.crossing ? std::string("its surface passes through itself")
                                 : std::to_string(info.bound_only + info.unbounded) + " of its " +
                                       std::to_string(info.faces) + " faces are not evaluated"),
            "The shape cannot be built. State the solid as not exact.");
      return {};
    }
    const auto known = std::find(out_.face_sets.begin(), out_.face_sets.end(), set);
    leaf.resource = static_cast<std::uint32_t>(known - out_.face_sets.begin());
    if (known == out_.face_sets.end()) {
      out_.face_sets.push_back(std::move(set));
    }
    leaf.bounds = world_box(leaf.place, info.bounds);
    return push(leaf);
  }
```
<!-- context:end -->

## Connections
- [[dot-error()]] - `calls` [EXTRACTED]
- [[dot-instance_of()]] - `calls` [EXTRACTED]
- [[dot-lower()]] - `calls` [EXTRACTED]
- [[dot-push()_2]] - `calls` [EXTRACTED]
- [[dot-world_box()]] - `calls` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node_17]] - `references` [EXTRACTED]
- [[Slot_1]] - `references` [EXTRACTED]
- [[describe()_1]] - `calls` [EXTRACTED]
- [[finish_placement()]] - `calls` [EXTRACTED]
- [[resources_]] - `calls` [INFERRED]
- [[to_hex()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_27