---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# part_twin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:46)

```cpp
// The three parts of the plate-and-bolts assembly as primitives, each in its own frame.
NodeId part_twin(Graph& g, const std::string& name) {
  if (name == "plate") return box_between(g, {0, 0, 0}, {80.0, 60.0, 8.0});
  if (name == "bolt") return cylinder_at(g, {0, 0, 0}, {0, 0, 1}, 4.0, 0.0, 20.0);
  if (name == "pin") return moved(g, g.add(Kind::Cone, {}, {3.0, 5.0, 12.0}), {0.0, 0.0, 6.0});
  return NodeId{};
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[box_between()]] - `calls` [INFERRED]
- [[cylinder_at()]] - `calls` [INFERRED]
- [[moved()_2]] - `calls` [INFERRED]
- [[reference()]] - `calls` [EXTRACTED]
- [[string_104]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts