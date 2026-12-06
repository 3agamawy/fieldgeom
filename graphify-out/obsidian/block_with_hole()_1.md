---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# block_with_hole()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:62)

```cpp
Shape block_with_hole() {
  Shape s;
  fg::graph::Graph& g = s.graph;
  const ParamId d = g.add_param("hole_diameter", 10.0);
  const NodeId block = g.add(Kind::Box, {}, {40.0, 30.0, 12.0}, "block");
  const NodeId drill = g.add(Kind::Cylinder, {}, {Scalar(d), 20.0}, "drill");
  s.root = g.add(Kind::Difference, {block, drill}, {}, "block with hole");

  Feature base;
  base.name = "block";
  base.kind = "base";
  base.makers = {block};
  base.faces = {{"top", 1, {block, 5}}, {"bottom", 1, {block, 4}}};
  Feature hole;
  hole.name = "H1";
  hole.kind = "hole";
  hole.makers = {drill};
  // The tool is longer than the block is thick: it passes beyond both faces, and its two ends
  // are openings.
  hole.faces = {{"wall", 1, {drill, 0}}, {"entry", 1, {drill, 2}}, {"exit", 1, {drill, 1}}};
  hole.inputs = {FaceRef{kBase, "top", 1}};
  hole.relations = {{fg::graph::RelationKind::DependsOn, kBase}};
  hole.note = "clearance hole for a pin";
  Datum axis;
  axis.name = "hole axis";
  axis.kind = fg::graph::DatumKind::Axis;
  axis.args = {0.0, 0.0, 0.0, 0.0, 0.0, 1.0};
  must(s, {fg::graph::DeclareFeature{base}, fg::graph::DeclareFeature{hole},
           fg::graph::AddDatum{axis}});
  return s;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [INFERRED]
- [[Scalar]] - `calls` [INFERRED]
- [[Shape_13]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[must()]] - `calls` [EXTRACTED]
- [[plate_with_two_holes()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds