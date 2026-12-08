---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 77"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_77
---

# .solids()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:65)

```cpp
  // One FaceSet node per solid, and one node per part.
  bool solids() {
    std::size_t total = 0;
    for (const io::Part& part : s_.import.parts) total += part.model.solids.size();
    std::size_t done = 0;
    part_nodes_.assign(s_.import.parts.size(), NodeId{});
    part_used_.assign(s_.import.parts.size(), false);
    for (std::size_t p = 0; p < s_.import.parts.size(); ++p) {
      const io::Part& part = s_.import.parts[p];
      std::vector<NodeId> nodes;
      for (std::size_t k = 0; k < part.model.solids.size(); ++k) {
        if (job_.cancelled()) return false;
        job_.report("preparing the solids",
                    0.9 * static_cast<double>(done++) / static_cast<double>(total));
        const double tolerance = k < part.check.solids.size()
                                     ? part.check.solids[k].measured_tolerance
                                     : part.check.measured_tolerance;
        SceneSolid solid;
        solid.part = static_cast<std::uint32_t>(p);
        solid.solid = static_cast<std::uint32_t>(k);
        solid.set = brep::FaceSet::build(part.model, solid.solid, tolerance, s_.diagnostics);
        const brep::FaceSetInfo& info = solid.set->info();
        const bool exact =
            info.bound_only == 0 && info.unbounded == 0 && info.closed && !info.crossing;
        const std::string& name = part.model.solids[k].name;
        solid.node = s_.graph.add_face_set(graph::ResourceId{info.id}, exact,
                                           name.empty() ? part.name : name);
        nodes.push_back(solid.node);
        s_.solids.push_back(std::move(solid));
      }
      part_nodes_[p] = unite(nodes, part.name);
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_6]] - `calls` [EXTRACTED]
- [[dot-unite()]] - `calls` [EXTRACTED]
- [[Builder_4]] - `method` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_77