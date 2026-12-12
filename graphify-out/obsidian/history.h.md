---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# history.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/graph/history.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/history.h) · 94 lines

Recent commits:

- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Edits of a shape are commands, and a history of them gives undo and redo
// (docs/ARCHITECTURE.md, section 12.3). A shape is a value: a command makes a new one and leaves
// the old one as it was, so undo is going back to the shape before and has no inverse operation
// to get wrong.
//
// The commands are typed values here. Their JSON form, which the service and the scripts will
// send, comes with the service (P4); the names below are the ones it will use.
```

> [!abstract]- Full source (94 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Edits of a shape are commands, and a history of them gives undo and redo
> // (docs/ARCHITECTURE.md, section 12.3). A shape is a value: a command makes a new one and leaves
> // the old one as it was, so undo is going back to the shape before and has no inverse operation
> // to get wrong.
> //
> // The commands are typed values here. Their JSON form, which the service and the scripts will
> // send, comes with the service (P4); the names below are the ones it will use.
> #pragma once
>
> #include <cstddef>
> #include <span>
> #include <string>
> #include <string_view>
> #include <variant>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace fg::graph {
>
> struct SetParam {  // "graph.set_param"
>   ParamId id;
>   double value = 0.0;
> };
> struct AddNode {  // "graph.add_node": node.id is not used, the node gets the graph's next id
>   Node node;
> };
> struct SetNode {  // "graph.set_node": replaces the node that has node.id
>   Node node;
> };
> struct SetSuppressed {  // "graph.suppress"
>   NodeId node;
>   bool suppressed = true;
> };
> // "graph.remove_node": the node goes, and so does every mention of it as an input. Refused when
> // that would leave another node with fewer inputs than its kind takes.
> struct RemoveNode {
>   NodeId node;
> };
> struct SetRoot {  // "graph.set_root"
>   NodeId root;
> };
> struct DeclareFeature {  // "feature.declare": feature.id is not used
>   Feature feature;
> };
> struct SetFeature {  // "feature.set": replaces the feature that has feature.id
>   Feature feature;
> };
> struct RemoveFeature {  // "feature.remove"
>   FeatureId id;
> };
> struct AddDatum {  // "datum.add": datum.id is not used
>   Datum datum;
> };
> struct RemoveDatum {  // "datum.remove"
>   DatumId id;
> };
> using Command = std::variant<SetParam, AddNode, SetNode, SetSuppressed, RemoveNode, SetRoot,
>                              DeclareFeature, SetFeature, RemoveFeature, AddDatum, RemoveDatum>;
> std::string_view type_of(const Command& command);
>
> // Applies the commands in order, all or none. False: `shape` is untouched and `found` says which
> // command was refused and why. The shape that results must be one that can be built: a graph the
> // rules of graph.h refuse is not accepted as the result of an edit.
> bool apply(Shape& shape, std::span<const Command> commands, Diagnostics& found);
>
> // The revisions of one shape. Applying after an undo drops the revisions that were undone: the
> // architecture's branches are not kept yet.
> class History {
>  public:
>   explicit History(Shape first);
>
>   const Shape& head() const { return revisions_[at_]; }
>   // One entry: several commands that belong together are one step of undo.
>   bool apply(std::span<const Command> commands, std::string_view label, Diagnostics& found);
>   bool apply(const Command& command, Diagnostics& found);
>   bool undo();  // false when there is nothing before
>   bool redo();  // false when there is nothing after
>
>   std::size_t at() const { return at_; }                  // 0: the first shape
>   std::size_t size() const { return revisions_.size(); }  // revisions, the first included
>   std::string_view label(std::size_t revision) const { return labels_[revision]; }
>
>  private:
>   std::vector<Shape> revisions_;
>   std::vector<std::string> labels_;
>   std::size_t at_ = 0;
> };
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[AddDatum]] - `contains` [EXTRACTED]
- [[AddNode]] - `contains` [EXTRACTED]
- [[Command]] - `contains` [EXTRACTED]
- [[Commands as built in step 2c eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)]] - `rationale_for` [INFERRED]
- [[DeclareFeature]] - `contains` [EXTRACTED]
- [[History]] - `contains` [EXTRACTED]
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - `rationale_for` [INFERRED]
- [[RemoveDatum]] - `contains` [EXTRACTED]
- [[RemoveFeature]] - `contains` [EXTRACTED]
- [[RemoveNode]] - `contains` [EXTRACTED]
- [[SetFeature]] - `contains` [EXTRACTED]
- [[SetNode]] - `contains` [EXTRACTED]
- [[SetParam]] - `contains` [EXTRACTED]
- [[SetRoot]] - `contains` [EXTRACTED]
- [[SetSuppressed]] - `contains` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[design_speed.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[fgmodel.cpp]] - `imports` [EXTRACTED]
- [[history.cpp]] - `imports` [EXTRACTED]
- [[scene.cpp]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[variant]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344