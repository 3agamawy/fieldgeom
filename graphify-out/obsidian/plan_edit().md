---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L204"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# plan_edit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:204](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:204)

```cpp
EditPlan plan_edit(const graph::Shape& shape, const EditBook& book, NodeId solid,
                   const RoundFeatures& recognised, std::uint32_t index, const RoundEdit& edit,
                   double size, double tolerance) {
  if (index >= recognised.list.size()) return refuse("the part has no such feature");
  const RoundFeature& f = recognised.list[index];
  if (f.state != Recognition::Recognized) {
    return refuse("the feature is " + std::string(recognition_name(f.state)) + ": " + f.reason);
  }
  if (f.kind == RoundKind::Countersink) {
    return refuse("a countersink is edited with its hole: edit the hole it belongs to");
  }
  if (f.kind != RoundKind::Hole && f.kind != RoundKind::Boss) {
    return refuse("edits of a " + std::string(round_kind_name(f.kind)) + " are not built");
  }
  if (shape.graph.find(solid) == nullptr) return refuse("the shape has no such solid");
  const Vec3 axis = unit(f.to - f.from);
  if (!(norm(f.to - f.from) > 0.0) || !(f.radius > 0.0)) {
    return refuse("the feature has no length or no radius");
  }

  EditPlan plan;
  plan.book = book;
  const std::size_t known = find_edit(book, solid, f);
  EditedRound e;
  if (known < book.edits.size()) {
    e = book.edits[known];
  } else {
    e.solid = solid;
    e.imported = f;
    e.radius = f.radius;
    e.over = std::max({64.0 * tolerance, 1e-5 * (std::isfinite(size) ? size : 1.0), 1e-6});
    if (!f.material) {
      for (const RoundFeature& c : recognised.list) {
        if (c.kind == RoundKind::Countersink && c.of == index &&
            c.state == Recognition::Recognized) {
          e.with.push_back(c);
        }
      }
    }
  }
  switch (edit.op) {
    case EditOp::Resize:
      if (!std::isfinite(edit.radius) || !(edit.radius > 0.0)) {
        return refuse("a radius above 0 is needed");
      }
      e.radius = edit.radius;
      e.removed = false;
      break;
    case EditOp::Move:
      if (!is_finite(edit.by) || !(norm(edit.by) > 0.0)) {
        return refuse("a move needs a distance");
      }
      if (std::abs(dot(edit.by, axis)) > 1e-9 * (1.0 + norm(edit.by))) {
        return refuse(
            "a move along the feature's own axis is a change of its depth or height, "
            "which is not built: move it square to its axis");
      }
      e.shift = e.shift + edit.by;
      e.removed = false;
      break;
    case EditOp::Remove:
      e.removed = true;
      break;
  }
  for (const RoundFeature& c : e.with) {
    if (!(c.radius + (e.radius - f.radius) > 0.0)) {
      return refuse("the countersink that goes with the hole would have no radius left");
    }
  }
  plan.label = std::string(edit_op_name(edit.op)) + " " + what_of(f);
  const Pieces made = pieces(e);

  if (known < book.edits.size()) {
    // Edited before: its nodes are there. Only what makes it again changes.
    for (std::size_t i = 0; i < made.makers.size(); ++i) {
      Node leaf = primitive(made.makers[i], {});
      const Node* old_leaf = shape.graph.find(e.maker_leaves[i]);
      const Node* old_place = shape.graph.find(e.makers[i]);
      if (old_leaf == nullptr || old_place == nullptr) {
        return refuse("the nodes of the earlier edit are no longer in the shape");
```
*… 89 more lines: [src/feature/edit.cpp:204-372](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:204)*
<!-- context:end -->

## Connections
- [[dot-next_node_id()]] - `calls` [INFERRED]
- [[dot-nodes()]] - `calls` [INFERRED]
- [[EditBook]] - `references` [EXTRACTED]
- [[EditPlan]] - `references` [EXTRACTED]
- [[Graph]] - `references` [INFERRED]
- [[NodeId]] - `references` [EXTRACTED]
- [[RoundEdit_2]] - `references` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[Shape_7]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[edit_op_name()]] - `calls` [EXTRACTED]
- [[find_edit()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[pieces()]] - `calls` [EXTRACTED]
- [[placed()_1]] - `calls` [EXTRACTED]
- [[primitive()]] - `calls` [EXTRACTED]
- [[recognition_name()]] - `calls` [INFERRED]
- [[refuse()]] - `calls` [EXTRACTED]
- [[round_kind_name()]] - `calls` [INFERRED]
- [[uint32_t_25]] - `references` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]
- [[what_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172