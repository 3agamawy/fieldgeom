---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L344"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# tower()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:344](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:344)

```cpp
// The box of box.stp, used ten times by a component that is used ten times, and so on.
fg::io::ImportResult tower(std::uint32_t levels) {
  fg::io::ImportResult r = import_step("box.stp");
  EXPECT_EQ(r.assembly.components.size(), 1U);
  for (std::uint32_t level = 1; level <= levels; ++level) {
    fg::io::Component c;
    c.name = "level " + std::to_string(level);
    for (int k = 0; k < 10; ++k) {
      fg::io::Occurrence o;
      o.component = level - 1;
      o.name = "use " + std::to_string(k);
      o.to_parent.origin = {50.0 * k * std::pow(10.0, level), 0.0, 0.0};
      c.children.push_back(o);
    }
    r.assembly.components.push_back(c);
  }
  r.assembly.roots = {levels};
  return r;
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data