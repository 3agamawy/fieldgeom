---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# reference()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:59](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:59)

```cpp
std::vector<RefPart> reference(const fg::io::ImportResult& r) {
  std::vector<RefPart> out;
  const bool whole = fg::io::visit(r.assembly, 1000, [&](const fg::io::Placed& placed) {
    const fg::io::Component& c = r.assembly.components[placed.component];
    if (c.part < 0) return;
    Graph g;
    const NodeId twin = part_twin(g, r.parts[static_cast<std::size_t>(c.part)].name);
    EXPECT_NE(twin.v, 0U) << r.parts[static_cast<std::size_t>(c.part)].name;
    const Frame3& f = placed.to_root;
    const NodeId root = g.add(Kind::Transform, {twin},
                              {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x,
                               f.y.y, f.y.z, f.z.x, f.z.y, f.z.z});
    const Compiled compiled = fg::compile::compile(g, root);
    EXPECT_NE(compiled.program, nullptr);
    out.push_back({static_cast<std::uint32_t>(c.part), placed.path, compiled.program});
  });
  EXPECT_TRUE(whole);
  return out;
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[RefPart]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[part_twin()]] - `calls` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts