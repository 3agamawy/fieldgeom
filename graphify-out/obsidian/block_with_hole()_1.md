---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# block_with_hole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:166)

```cpp
// ---------------------------------------------------------------------------------- the shapes
// The block of the hole test (criterion 25): 40 x 30 x 12, minus a through hole whose diameter
// is a named parameter. The drill is longer than the block is thick: features overlap.
Shape block_with_hole() {
  Shape s;
  fg::graph::Graph& g = s.graph;
  const fg::graph::ParamId d = g.add_param("hole_diameter", 10.0);
  const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
  const NodeId drill = g.add(Kind::Cylinder, {}, {Scalar(d), 20.0}, "drill");
  s.root = g.add(Kind::Difference, {block, drill}, {}, "block with hole");
  return s;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[Scalar]] - `calls` [INFERRED]
- [[Shape_11]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[edited()_1]] - `calls` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission