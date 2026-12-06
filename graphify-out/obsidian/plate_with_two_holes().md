---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L522"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# plate_with_two_holes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:522](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:522)

```cpp
Shape plate_with_two_holes() {
  Shape s = block_with_hole();
  Node tool;
  tool.kind = Kind::Cylinder;
  tool.name = "drill 2";
  tool.args = {6.0, 20.0};
  Node moved;
  moved.kind = Kind::Transform;
  moved.name = "second hole";
  moved.inputs = {NodeId{4}};
  moved.args = {12.0, 0.0, 0.0};
  Node part = *s.graph.find(NodeId{3});
  part.inputs.push_back(NodeId{5});
  Feature hole;
  hole.name = "H2";
  hole.kind = "hole";
  hole.makers = {NodeId{5}};
  hole.faces = {
      {"wall", 1, {NodeId{4}, 0}}, {"entry", 1, {NodeId{4}, 2}}, {"exit", 1, {NodeId{4}, 1}}};
  Feature note;
  note.name = "pitch";
  note.kind = "other";
  note.note = "the two holes are 12 apart";
  note.inputs = {FaceRef{kHole, "wall", 1}, FaceRef{kSecondHole, "wall", 1},
                 FaceRef{kBase, "top", 1}};
  must(s, {fg::graph::AddNode{tool}, fg::graph::AddNode{moved}, fg::graph::SetNode{part},
           fg::graph::DeclareFeature{hole}, fg::graph::DeclareFeature{note}});
  return s;
}
```
<!-- context:end -->

## Connections
- [[Shape_13]] - `references` [EXTRACTED]
- [[TEST()_14]] - `calls` [EXTRACTED]
- [[block_with_hole()_1]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[must()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds