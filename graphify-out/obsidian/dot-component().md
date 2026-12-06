---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L175"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .component()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:175](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:175)

```cpp
  void component(std::uint32_t c) {
    const io::Component& component = *at(c);
    std::vector<NodeId> inputs;
    if (component.part >= 0 && static_cast<std::size_t>(component.part) < part_nodes_.size()) {
      const std::size_t p = static_cast<std::size_t>(component.part);
      part_used_[p] = true;
      if (part_nodes_[p].v != 0) inputs.push_back(part_nodes_[p]);
    }
    for (std::size_t k = 0; k < component.children.size(); ++k) {
      const io::Occurrence& o = component.children[k];
      if (!usable(c, o)) {
        s_.diagnostics.add(
            Severity::Error, "scene.bad_occurrence", o.source, 0,
            "occurrence \"" + o.name + "\" in component \"" + component.name +
                (o.component < rank_.size() ? "\" uses a component that contains it"
                                            : "\" names a component that does not exist"),
            "this use is left out of the field");
        continue;
      }
      if (s_.components[o.component].v == 0) continue;  // nothing to place
      const Frame3& f = o.to_parent;
      const graph::Scalar frame[12] = {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z,
                                       f.y.x,      f.y.y,      f.y.z,      f.z.x, f.z.y, f.z.z};
      const NodeId child = s_.components[o.component];
      const NodeId placed =
          s_.graph.add(Kind::Transform, std::span<const NodeId>(&child, 1), frame, o.name);
      s_.occurrences.push_back({placed, c, static_cast<std::uint32_t>(k)});
      inputs.push_back(placed);
    }
    s_.components[c] = unite(inputs, component.name);
  }
```
<!-- context:end -->

## Connections
- [[dot-at()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-unite()]] - `calls` [EXTRACTED]
- [[dot-usable()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data