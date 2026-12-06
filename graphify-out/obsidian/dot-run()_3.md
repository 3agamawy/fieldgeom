---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:26)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-component()]] - `calls` [EXTRACTED]
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[dot-order()]] - `calls` [EXTRACTED]
- [[dot-solids()]] - `calls` [EXTRACTED]
- [[dot-unite()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[resources()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data