---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 77"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_77
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:23)

```cpp
class Builder {
 public:
  Builder(Scene& scene, JobContext& job, const brep::FaceSetOptions& options)
      : s_(scene), job_(job), options_(options) {}

  // False: the job was cancelled.
  bool run() {
    if (!solids()) return false;
    const io::Assembly& assembly = s_.import.assembly;
    s_.components.assign(assembly.components.size(), NodeId{});
    placed_.assign(assembly.components.size(), 0);
    order();
    if (!count()) return true;  // refused, and said so

    for (const std::uint32_t c : order_) component(c);
    std::vector<NodeId> tops;
    for (const std::uint32_t r : assembly.roots) {
      if (r < s_.components.size() && s_.components[r].v != 0) tops.push_back(s_.components[r]);
    }
    for (std::size_t p = 0; p < part_nodes_.size(); ++p) {
      if (part_nodes_[p].v == 0 || part_used_[p]) continue;
      const io::Part& part = s_.import.parts[p];
      s_.diagnostics.add(Severity::Warning, "scene.part_not_placed", part.source, 0,
                         "part \"" + part.name + "\" is used by no component of the assembly",
                         "it is kept where its own coordinates put it");
      tops.push_back(part_nodes_[p]);
    }
    s_.root = unite(tops, s_.import.file.name);
    if (s_.root.v == 0) {
      s_.diagnostics.add(Severity::Warning, "scene.empty", SourceRef{}, 0,
                         "the import holds no solid", "there is nothing to evaluate");
      return true;
    }
    if (job_.cancelled()) return false;
    job_.report("compiling the field", 0.9);
    compile::Compiled compiled = compile::compile(s_.graph, s_.root, resources(s_));
    for (Diagnostic& d : compiled.diagnostics) s_.diagnostics.add(std::move(d));
    s_.program = std::move(compiled.program);
    return true;
  }

 private:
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
        SceneSolid solid;
        solid.part = static_cast<std::uint32_t>(p);
        solid.solid = static_cast<std::uint32_t>(k);
        // With the gap of each edge, so that a bound holds only those that matter where it is.
        solid.set =
            brep::FaceSet::build(part.model, solid.solid, part.check, s_.diagnostics, options_);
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

  NodeId unite(const std::vector<NodeId>& inputs, const std::string& name) {
    if (inputs.empty()) return {};
    if (inputs.size() == 1) return inputs[0];
    return s_.graph.add(Kind::Union, std::span<const NodeId>(inputs),
```
*… 116 more lines: [src/api/scene.cpp:23-218](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:23)*
<!-- context:end -->

## Connections
- [[dot-Builder()_1]] - `method` [EXTRACTED]
- [[dot-at()_2]] - `method` [EXTRACTED]
- [[dot-component()]] - `method` [EXTRACTED]
- [[dot-count()_3]] - `method` [EXTRACTED]
- [[dot-order()]] - `method` [EXTRACTED]
- [[dot-run()_6]] - `method` [EXTRACTED]
- [[dot-solids()]] - `method` [EXTRACTED]
- [[dot-unite()]] - `method` [EXTRACTED]
- [[dot-usable()]] - `method` [EXTRACTED]
- [[F8 what an assembly gets wrong is reported, not dropped in silence]] - `rationale_for` [INFERRED]
- [[FaceSetOptions]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Scene_14]] - `references` [EXTRACTED]
- [[options__2]] - `defines` [EXTRACTED]
- [[part_nodes_]] - `defines` [EXTRACTED]
- [[part_used_]] - `defines` [EXTRACTED]
- [[placed__1]] - `defines` [EXTRACTED]
- [[rank_]] - `defines` [EXTRACTED]
- [[scene.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_108]] - `references` [EXTRACTED]
- [[uint64_t_74]] - `references` [EXTRACTED]
- [[vector_157]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_77