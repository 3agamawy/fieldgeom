---
source_file: "src/graph/history.cpp"
type: "code"
community: "Community 279"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# history.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/graph/history.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/history.cpp) · 203 lines

Recent commits:

- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (203 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/graph/history.h"
>
> #include <algorithm>
> #include <cmath>
> #include <utility>
>
> namespace fg::graph {
> namespace {
>
> // Applies one command to the shape. What it returns is the reason it was refused, or nothing.
> struct Apply {
>   Shape& shape;
>
>   std::string operator()(const SetParam& c) const {
>     if (shape.graph.find_param(c.id) == nullptr) {
>       return "there is no parameter #" + std::to_string(c.id.v);
>     }
>     if (!std::isfinite(c.value)) {
>       return "the new value is not a finite number";
>     }
>     shape.graph = shape.graph.with_param(c.id, c.value);
>     return {};
>   }
>   std::string operator()(const AddNode& c) const {
>     Node n = c.node;
>     n.id = shape.graph.add(n.kind, std::span<const NodeId>(n.inputs),
>                            std::span<const Scalar>(n.args), n.name);
>     shape.graph = shape.graph.with_node(n);  // the resources and the suppressed flag as well
>     return {};
>   }
>   std::string operator()(const SetNode& c) const {
>     if (shape.graph.find(c.node.id) == nullptr) {
>       return "there is no node #" + std::to_string(c.node.id.v);
>     }
>     shape.graph = shape.graph.with_node(c.node);
>     return {};
>   }
>   std::string operator()(const SetSuppressed& c) const {
>     const Node* found = shape.graph.find(c.node);
>     if (found == nullptr) {
>       return "there is no node #" + std::to_string(c.node.v);
>     }
>     Node n = *found;
>     n.suppressed = c.suppressed;
>     shape.graph = shape.graph.with_node(n);
>     return {};
>   }
>   std::string operator()(const RemoveNode& c) const {
>     if (shape.graph.find(c.node) == nullptr) {
>       return "there is no node #" + std::to_string(c.node.v);
>     }
>     if (c.node == shape.root) {
>       return "node #" + std::to_string(c.node.v) + " is the shape itself: set another root first";
>     }
>     shape.graph = shape.graph.without_node(c.node);
>     return {};
>   }
>   std::string operator()(const SetRoot& c) const {
>     if (shape.graph.find(c.root) == nullptr) {
>       return "there is no node #" + std::to_string(c.root.v);
>     }
>     shape.root = c.root;
>     return {};
>   }
>   std::string operator()(const DeclareFeature& c) const {
>     Feature f = c.feature;
>     f.id = FeatureId{shape.features.next_feature++};
>     shape.features.list.push_back(std::move(f));
>     return {};
>   }
>   std::string operator()(const SetFeature& c) const {
>     for (Feature& f : shape.features.list) {
>       if (f.id == c.feature.id) {
>         f = c.feature;
>         return {};
>       }
>     }
>     return "there is no feature #" + std::to_string(c.feature.id.v);
>   }
>   std::string operator()(const RemoveFeature& c) const {
>     std::vector<Feature>& list = shape.features.list;
>     const auto at =
>         std::find_if(list.begin(), list.end(), [&](const Feature& f) { return f.id == c.id; });
>     if (at == list.end()) {
>       return "there is no feature #" + std::to_string(c.id.v);
>     }
>     list.erase(at);
>     // A relation to it has nothing left to point at. A reference to one of its faces stays, and
>     // is reported as not found by whoever resolves it.
>     for (Feature& f : list) {
>       std::erase_if(f.relations, [&](const Relation& r) { return r.to == c.id; });
>     }
>     return {};
>   }
>   std::string operator()(const AddDatum& c) const {
>     Datum d = c.datum;
>     d.id = DatumId{shape.features.next_datum++};
>     shape.features.datums.push_back(std::move(d));
>     return {};
>   }
>   std::string operator()(const RemoveDatum& c) const {
>     std::vector<Datum>& datums = shape.features.datums;
>     const auto at =
>         std::find_if(datums.begin(), datums.end(), [&](const Datum& d) { return d.id == c.id; });
>     if (at == datums.end()) {
>       return "there is no datum #" + std::to_string(c.id.v);
>     }
>     datums.erase(at);
>     return {};
>   }
> };
>
> struct TypeOf {
>   std::string_view operator()(const SetParam&) const { return "graph.set_param"; }
>   std::string_view operator()(const AddNode&) const { return "graph.add_node"; }
>   std::string_view operator()(const SetNode&) const { return "graph.set_node"; }
>   std::string_view operator()(const SetSuppressed&) const { return "graph.suppress"; }
>   std::string_view operator()(const RemoveNode&) const { return "graph.remove_node"; }
>   std::string_view operator()(const SetRoot&) const { return "graph.set_root"; }
>   std::string_view operator()(const DeclareFeature&) const { return "feature.declare"; }
>   std::string_view operator()(const SetFeature&) const { return "feature.set"; }
>   std::string_view operator()(const RemoveFeature&) const { return "feature.remove"; }
>   std::string_view operator()(const AddDatum&) const { return "datum.add"; }
>   std::string_view operator()(const RemoveDatum&) const { return "datum.remove"; }
> };
>
> }  // namespace
>
> std::string_view type_of(const Command& command) { return std::visit(TypeOf{}, command); }
>
> bool apply(Shape& shape, std::span<const Command> commands, Diagnostics& found) {
>   Shape next = shape;
>   std::size_t number = 0;
>   for (const Command& command : commands) {
>     ++number;
>     const std::string why = std::visit(Apply{next}, command);
>     if (!why.empty()) {
>       found.add(
>           Severity::Error, "edit.refused", SourceRef{}, 0,
>           "command " + std::to_string(number) + " (" + std::string(type_of(command)) + "): " + why,
>           "Nothing was changed.");
>       return false;
>     }
>   }
>   // An edit must leave a shape that can be built, and records that are in order.
>   bool ok = true;
>   std::vector<Diagnostic> wrong = next.graph.validate(next.root);
>   const std::vector<Diagnostic> records = validate(next.features, next.graph);
>   wrong.insert(wrong.end(), records.begin(), records.end());
>   for (Diagnostic& d : wrong) {
>     if (d.severity == Severity::Error) {
>       ok = false;
>       d.effect = "Nothing was changed.";
>     }
>     found.add(std::move(d));
>   }
>   if (!ok) {
>     return false;
>   }
>   shape = std::move(next);
>   return true;
> }
>
> History::History(Shape first) {
>   revisions_.push_back(std::move(first));
>   labels_.emplace_back("start");
> }
>
> bool History::apply(std::span<const Command> commands, std::string_view label, Diagnostics& found) {
>   Shape next = head();
>   if (!graph::apply(next, commands, found)) {
>     return false;
>   }
>   revisions_.resize(at_ + 1);
>   labels_.resize(at_ + 1);
>   revisions_.push_back(std::move(next));
>   labels_.emplace_back(label);
>   ++at_;
>   return true;
> }
>
> bool History::apply(const Command& command, Diagnostics& found) {
>   return apply(std::span<const Command>(&command, 1), type_of(command), found);
> }
>
> bool History::undo() {
>   if (at_ == 0) {
>     return false;
>   }
>   --at_;
>   return true;
> }
>
> bool History::redo() {
>   if (at_ + 1 >= revisions_.size()) {
>     return false;
>   }
>   ++at_;
>   return true;
> }
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Apply]] - `contains` [EXTRACTED]
- [[HistoryHistory()]] - `contains` [EXTRACTED]
- [[Historyapply()]] - `contains` [EXTRACTED]
- [[Historyredo()]] - `contains` [EXTRACTED]
- [[Historyundo()]] - `contains` [EXTRACTED]
- [[L10 a node whose removal would leave a Boolean with too few inputs cannot be removed alone; a feature whose maker is gone is the state missing, not a file error]] - `rationale_for` [INFERRED]
- [[L9 undo and redo move along a list of whole shapes; an edit after an undo drops what was undone]] - `rationale_for` [INFERRED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[TypeOf]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[apply()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[type_of()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279