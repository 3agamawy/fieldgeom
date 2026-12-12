---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# edit.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/feature/edit.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h) · 123 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Edits of a recognised round feature of an imported part (docs/specs/PHASE_1_5.md, #24): a new
// size, a new place, or its removal. An edit is a field operation and nothing else. The imported
// solid stays one leaf of the graph and is never changed, the STEP file is never written, and
// no boundary model is edited: there is no B-rep kernel here.
//
// How a hole is edited. A plug is joined to the solid: a cylinder a little wider than the hole
// (and a cone for each countersink that goes with it), so that no skin of zero thickness is left
// where the wall was. The plug ends flush with the faces the hole opens on, and reaches a little
// below a floor. A new size or place then cuts the hole again, with a cutter that passes a little
// beyond the open ends. A removal leaves the cutter out. A boss is edited the other way round: it
// is cut off down to the face it stands on, and a new one is joined on.
//
// Each edit is a list of commands for the history of fieldgeom/graph/history.h: one entry, so
// one step of undo. The new faces are faces of the plug and of the cutter, their records name
// those nodes, and a feature record of the shape owns the nodes. Every other face keeps its
// record bit for bit, because its leaf is the same node as before.
//
// What an edited feature is afterwards is asked of the field, never assumed (status below):
//   ok         as it was imported: not edited
//   changed    edited, and the result is what was asked for
//   ambiguous  edited, and the edit reaches a neighbour or the outside of the part: its new wall
//              is not whole, or its plug meets another opening. The faces it reaches are named
//   broken     edited, and its new faces show nowhere on the part
// Only a `recognized` feature is edited (fieldgeom/feature/recognise.h).
```

> [!abstract]- Full source (123 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Edits of a recognised round feature of an imported part (docs/specs/PHASE_1_5.md, #24): a new
> // size, a new place, or its removal. An edit is a field operation and nothing else. The imported
> // solid stays one leaf of the graph and is never changed, the STEP file is never written, and
> // no boundary model is edited: there is no B-rep kernel here.
> //
> // How a hole is edited. A plug is joined to the solid: a cylinder a little wider than the hole
> // (and a cone for each countersink that goes with it), so that no skin of zero thickness is left
> // where the wall was. The plug ends flush with the faces the hole opens on, and reaches a little
> // below a floor. A new size or place then cuts the hole again, with a cutter that passes a little
> // beyond the open ends. A removal leaves the cutter out. A boss is edited the other way round: it
> // is cut off down to the face it stands on, and a new one is joined on.
> //
> // Each edit is a list of commands for the history of fieldgeom/graph/history.h: one entry, so
> // one step of undo. The new faces are faces of the plug and of the cutter, their records name
> // those nodes, and a feature record of the shape owns the nodes. Every other face keeps its
> // record bit for bit, because its leaf is the same node as before.
> //
> // What an edited feature is afterwards is asked of the field, never assumed (status below):
> //   ok         as it was imported: not edited
> //   changed    edited, and the result is what was asked for
> //   ambiguous  edited, and the edit reaches a neighbour or the outside of the part: its new wall
> //              is not whole, or its plug meets another opening. The faces it reaches are named
> //   broken     edited, and its new faces show nowhere on the part
> // Only a `recognized` feature is edited (fieldgeom/feature/recognise.h).
> #pragma once
>
> #include <cstdint>
> #include <map>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/feature/recognise.h"
> #include "fieldgeom/graph/history.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace fg::feature {
>
> enum class EditOp : std::uint8_t { Resize, Move, Remove };
> std::string_view edit_op_name(EditOp);
>
> struct RoundEdit {
>   EditOp op = EditOp::Remove;
>   double radius = 0.0;  // Resize: the new radius of the hole or boss, mm
>   Vec3 by;              // Move: in the solid's own frame, square to the feature's axis, mm
> };
>
> // What one imported feature has become. The book of a shape holds one of these for every
> // feature that was edited, in the order of their first edit.
> struct EditedRound {
>   graph::NodeId solid;             // the node of the imported solid
>   RoundFeature imported;           // the feature as it was recognised
>   std::vector<RoundFeature> with;  // a hole: the countersinks that go with it
>   graph::FeatureId feature;        // the record of the edit among the shape's features
>   bool removed = false;
>   double radius = 0.0;                      // now
>   Vec3 shift;                               // now, from where it was imported
>   double over = 0.0;                        // how far a plug reaches into the material, mm
>   std::vector<graph::NodeId> plugs;         // placed nodes that take the imported feature away
>   std::vector<graph::NodeId> makers;        // placed nodes that make it again
>   std::vector<graph::NodeId> plug_leaves;   // the primitives under `plugs`, in their order
>   std::vector<graph::NodeId> maker_leaves;  // the primitives under `makers`, in their order
>   graph::NodeId below;  // what stood for the solid before this feature was edited
>   graph::NodeId first;  // the two nodes that wrap it: `first` takes `below`, `last` takes `first`
>   graph::NodeId last;
>   friend bool operator==(const EditedRound&, const EditedRound&) = default;
> };
>
> struct EditBook {
>   std::vector<EditedRound> edits;
>   // The node that stands for each edited solid now: the last wrap above it.
>   std::map<std::uint64_t, graph::NodeId> top;
>   friend bool operator==(const EditBook&, const EditBook&) = default;
> };
>
> struct EditPlan {
>   bool ok = false;
>   std::string why;                       // refused: why
>   std::vector<graph::Command> commands;  // one entry of the history
>   std::string label;                     // of that entry
>   EditBook book;                         // the book once the commands are applied
> };
>
> // The commands for one edit of feature number `index` of `recognised`, which is the list for the
> // solid behind node `solid`. `size` is the longest side of that solid's box and `tolerance` its
> // largest gap (brep::FaceSetInfo): the plug reaches into the material by a small part of them.
> // Nothing is applied here: the caller gives the commands to the history.
> EditPlan plan_edit(const graph::Shape& shape, const EditBook& book, graph::NodeId solid,
>                    const RoundFeatures& recognised, std::uint32_t index, const RoundEdit& edit,
>                    double size, double tolerance);
>
> enum class EditState : std::uint8_t { Ok, Changed, Ambiguous, Broken };
> std::string_view edit_state_name(EditState);
>
> struct RoundStatus {
>   EditState state = EditState::Ok;
>   std::string reason;            // empty for ok
>   std::vector<PatchId> touched;  // ambiguous: the faces the edit reaches, sorted by their bits
>   std::uint32_t places = 0;      // places looked at on the new wall
>   std::uint32_t shown = 0;       // of them, on the part and named as the edit's own face
>   std::uint32_t bound_only = 0;  // of the answers, those that are a bound only
>   std::uint64_t asked = 0;
>   friend bool operator==(const RoundStatus&, const RoundStatus&) = default;
> };
>
> // What entry number `edit` of the book is now, asked of the field of the solid with its edits.
> // `resources`: where the imported solids are found (api::resources).
> RoundStatus status(const graph::Shape& shape, const EditBook& book, std::size_t edit,
>                    const compile::Resources& resources);
>
> // The entry of the book for a recognised feature of a solid, or the book's size when it was
> // never edited. A feature is known by its solid and the faces of its wall.
> std::size_t find_edit(const EditBook& book, graph::NodeId solid, const RoundFeature& feature);
>
> void write_json(const RoundStatus& status, JsonWriter& w);
>
> }  // namespace fg::feature
> ```
<!-- context:end -->

## Connections
- [[EditBook]] - `contains` [EXTRACTED]
- [[EditOp]] - `contains` [EXTRACTED]
- [[EditPlan]] - `contains` [EXTRACTED]
- [[EditState]] - `contains` [EXTRACTED]
- [[EditedRound]] - `contains` [EXTRACTED]
- [[RoundEdit]] - `contains` [EXTRACTED]
- [[RoundStatus]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[edit.cpp]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185