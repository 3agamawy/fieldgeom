---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# document.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/document.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp) · 279 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (279 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/api/document.h"
>
> #include <algorithm>
> #include <cmath>
> #include <span>
> #include <utility>
>
> #include "fieldgeom/compile/program.h"
>
> namespace fg::api {
>
> std::shared_ptr<const Scene> edited(const Scene& scene, const graph::Shape& shape,
>                                     std::string& why) {
>   // The placements the model has keep their numbers, so a face the edit does not touch keeps
>   // its record in every placement.
>   std::span<const compile::InstanceInfo> placements;
>   if (scene.program != nullptr) placements = scene.program->instances;
>   compile::Compiled compiled =
>       compile::compile(shape.graph, shape.root, resources(scene), placements);
>   if (compiled.program == nullptr) {
>     why = compiled.diagnostics.empty() ? "the edited part has no field"
>                                        : compiled.diagnostics.front().message;
>     return nullptr;
>   }
>   auto out = std::make_shared<Scene>();
>   out->import = scene.import;  // the file as it was read. An edit never changes it
>   out->graph = shape.graph;
>   out->root = shape.root;
>   out->features = shape.features;
>   out->components = scene.components;
>   out->solids = scene.solids;  // the same prepared solids: nothing is prepared again
>   out->occurrences = scene.occurrences;
>   out->diagnostics = scene.diagnostics;
>   for (Diagnostic& d : compiled.diagnostics) out->diagnostics.add(std::move(d));
>   out->program = std::move(compiled.program);
>   return out;
> }
>
> namespace {
>
> graph::Shape shape_of(const std::shared_ptr<const Scene>& scene) {
>   if (scene == nullptr) return {};
>   return graph::Shape{scene->graph, scene->root, scene->features};
> }
>
> }  // namespace
>
> Document::Document(std::shared_ptr<const Scene> scene) : history_(shape_of(scene)) {
>   scenes_.push_back(std::move(scene));
>   books_.push_back({});
> }
>
> std::shared_ptr<Document> Document::open(std::shared_ptr<const Scene> scene) {
>   return std::shared_ptr<Document>(new Document(std::move(scene)));
> }
>
> std::shared_ptr<const Scene> Document::scene() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return scenes_[history_.at()];
> }
>
> Document::Now Document::now() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return {scenes_[history_.at()], state_};
> }
>
> std::uint64_t Document::state() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return state_;
> }
>
> std::size_t Document::at() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return history_.at();
> }
>
> std::size_t Document::size() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return history_.size();
> }
>
> std::string Document::label(std::size_t revision) const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return revision < history_.size() ? std::string(history_.label(revision)) : std::string();
> }
>
> bool Document::design() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return scenes_[0] != nullptr && scenes_[0]->faces != nullptr;
> }
>
> // Called with the history already one step on: what was undone before is dropped, as the
> // history dropped it.
> void Document::push(std::shared_ptr<const Scene> scene, feature::EditBook book) {
>   scenes_.resize(history_.at());
>   books_.resize(history_.at());
>   scenes_.push_back(std::move(scene));
>   books_.push_back(std::move(book));
>   ++state_;
> }
>
> bool Document::set(std::span<const NewSize> sizes, std::string& why) {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   const std::shared_ptr<const Scene>& now = scenes_[history_.at()];
>   if (now == nullptr || now->faces == nullptr) {
>     why = "only a design has parameters";
>     return false;
>   }
>   if (sizes.empty()) {
>     why = "no parameter was named";
>     return false;
>   }
>   std::shared_ptr<const Scene> next = changed(*now, sizes, why);
>   if (next == nullptr) return false;
>   // The same change as commands, so that the history holds it as one step.
>   std::vector<graph::Command> commands;
>   for (const NewSize& size : sizes) {
>     for (const graph::Param& p : history_.head().graph.params()) {
>       if (p.name == size.name) commands.push_back(graph::SetParam{p.id, size.value});
>     }
>   }
>   Diagnostics found;
>   std::string label = "set";
>   for (const NewSize& size : sizes) label += " " + size.name;
>   if (!history_.apply(commands, label, found)) {
>     why = found.items().empty() ? "the change was refused" : found.items()[0].message;
>     return false;
>   }
>   push(std::move(next), books_[history_.at() - 1]);
>   return true;
> }
>
> const feature::RoundFeatures& Document::recognised(std::uint32_t solid) const {
>   const std::shared_ptr<const Scene>& first = scenes_[0];
>   if (recognised_.empty()) {
>     recognised_.resize(first->solids.size());
>     recognised_done_.assign(first->solids.size(), 0);
>   }
>   if (recognised_done_[solid] == 0) {
>     const SceneSolid& s = first->solids[solid];
>     recognised_[solid] = feature::recognise(first->import.parts[s.part].model, s.solid, *s.set);
>     recognised_done_[solid] = 1;
>   }
>   return recognised_[solid];
> }
>
> std::vector<RoundEntry> Document::round_features() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   std::vector<RoundEntry> out;
>   const std::shared_ptr<const Scene>& first = scenes_[0];
>   if (first == nullptr || first->faces != nullptr) return out;
>   const feature::EditBook& book = books_[history_.at()];
>   const compile::Resources where = resources(*first);
>   for (std::uint32_t s = 0; s < first->solids.size(); ++s) {
>     const feature::RoundFeatures& list = recognised(s);
>     for (std::uint32_t i = 0; i < list.list.size(); ++i) {
>       RoundEntry e;
>       e.solid = s;
>       e.index = i;
>       e.feature = list.list[i];
>       e.radius = e.feature.radius;
>       const std::size_t known = feature::find_edit(book, first->solids[s].node, e.feature);
>       if (known < book.edits.size()) {
>         e.edited = true;
>         e.removed = book.edits[known].removed;
>         e.radius = book.edits[known].radius;
>         e.shift = book.edits[known].shift;
>         e.status = feature::status(history_.head(), book, known, where);
>       }
>       out.push_back(std::move(e));
>     }
>   }
>   return out;
> }
>
> bool Document::edit(std::uint32_t solid, std::uint32_t index, const feature::RoundEdit& edit,
>                     std::string& why) {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   const std::shared_ptr<const Scene>& first = scenes_[0];
>   if (first == nullptr || first->program == nullptr) {
>     why = "the model has no field";
>     return false;
>   }
>   if (first->faces != nullptr) {
>     why = "a design is edited through its parameters";
>     return false;
>   }
>   if (solid >= first->solids.size()) {
>     why = "the model has no such solid";
>     return false;
>   }
>   const SceneSolid& s = first->solids[solid];
>   const brep::FaceSetInfo& info = s.set->info();
>   const Vec3 box = info.bounds.hi - info.bounds.lo;
>   const double size = std::max({box.x, box.y, box.z});
>   const feature::EditPlan plan =
>       feature::plan_edit(history_.head(), books_[history_.at()], s.node, recognised(solid), index,
>                          edit, size, info.tolerance);
>   if (!plan.ok) {
>     why = plan.why;
>     return false;
>   }
>   // Tried on a copy first: the history takes the step only when the edited part has a field.
>   graph::Shape trial = history_.head();
>   Diagnostics found;
>   const auto said = [&](const char* otherwise) {
>     why = found.items().empty() ? otherwise : found.items()[0].message;
>     return false;
>   };
>   if (!graph::apply(trial, plan.commands, found)) return said("the edit was refused");
>   std::shared_ptr<const Scene> next = edited(*scenes_[history_.at()], trial, why);
>   if (next == nullptr) return false;
>   if (!history_.apply(plan.commands, plan.label, found)) return said("the edit was refused");
>   push(std::move(next), plan.book);
>   return true;
> }
>
> bool Document::undo() {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   if (!history_.undo()) return false;
>   ++state_;
>   return true;
> }
>
> bool Document::redo() {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   if (!history_.redo()) return false;
>   ++state_;
>   return true;
> }
>
> void Document::write_round_features(JsonWriter& w) const {
>   const std::vector<RoundEntry> list = round_features();
>   const std::uint64_t now = state();
>   std::uint32_t recognized = 0;
>   std::uint32_t ambiguous = 0;
>   std::uint32_t unsupported = 0;
>   for (const RoundEntry& e : list) {
>     recognized += e.feature.state == feature::Recognition::Recognized ? 1 : 0;
>     ambiguous += e.feature.state == feature::Recognition::Ambiguous ? 1 : 0;
>     unsupported += e.feature.state == feature::Recognition::Unsupported ? 1 : 0;
>   }
>   w.begin_object();
>   w.key("state").count(now);
>   w.key("recognized").count(recognized);
>   w.key("ambiguous").count(ambiguous);
>   w.key("unsupported").count(unsupported);
>   w.key("features").begin_array();
>   for (const RoundEntry& e : list) {
>     w.begin_object();
>     w.key("solid").count(e.solid);
>     w.key("index").count(e.index);
>     feature::write_members(e.feature, w);
>     w.key("now").begin_object();
>     w.key("state").text(feature::edit_state_name(e.status.state));
>     w.key("reason").text(e.status.reason);
>     w.key("edited").flag(e.edited);
>     w.key("removed").flag(e.removed);
>     w.key("radius").number(e.radius);
>     w.key("shift").begin_array(true).number(e.shift.x).number(e.shift.y).number(e.shift.z);
>     w.end_array();
>     w.key("touched").begin_array(true);
>     for (const PatchId& p : e.status.touched) w.text(to_text(p));
>     w.end_array();
>     w.end_object();
>     w.end_object();
>   }
>   w.end_array();
>   w.end_object();
> }
>
> std::string Document::round_features_json() const {
>   JsonWriter w;
>   write_round_features(w);
>   return w.take();
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[DocumentDocument()]] - `contains` [EXTRACTED]
- [[Documentat()]] - `contains` [EXTRACTED]
- [[Documentdesign()]] - `contains` [EXTRACTED]
- [[Documentedit()]] - `contains` [EXTRACTED]
- [[Documentlabel()]] - `contains` [EXTRACTED]
- [[Documentnow()]] - `contains` [EXTRACTED]
- [[Documentopen()]] - `contains` [EXTRACTED]
- [[Documentpush()]] - `contains` [EXTRACTED]
- [[Documentrecognised()]] - `contains` [EXTRACTED]
- [[Documentredo()]] - `contains` [EXTRACTED]
- [[Documentround_features()]] - `contains` [EXTRACTED]
- [[Documentround_features_json()]] - `contains` [EXTRACTED]
- [[Documentscene()]] - `contains` [EXTRACTED]
- [[Documentset()]] - `contains` [EXTRACTED]
- [[Documentsize()]] - `contains` [EXTRACTED]
- [[Documentstate()]] - `contains` [EXTRACTED]
- [[Documentundo()]] - `contains` [EXTRACTED]
- [[Documentwrite_round_features()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[edited()_1]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[shape_of()_3]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225