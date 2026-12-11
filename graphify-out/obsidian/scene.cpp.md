---
source_file: "src/api/scene.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# scene.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/scene.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp) · 443 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- 2026-12-07 · `ff5a1bbd8` · Engine: designed parts give exact distances and run on the GPU
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature
- 2026-12-05 · `bfdd35604` · api, fg: a shape file loads, is probed and is cut like a STEP file
- 2026-12-05 · `83c345c0e` · api: a scene, an import as one field with its assembly (P2 step 9)

> [!abstract]- Full source (443 lines)
> ```cpp
> #include "fieldgeom/api/scene.h"
>
> #include <algorithm>
> #include <map>
> #include <span>
> #include <utility>
>
> #include "fieldgeom/boundary/table.h"
> #include "fieldgeom/graph/history.h"
> #include "fieldgeom/graph/shape.h"
>
> namespace fg::api {
>
> namespace {
>
> using graph::Kind;
> using graph::NodeId;
>
> // The numbers of the placed solids below a component, counted without walking the expanded tree.
> constexpr std::uint64_t kCountLimit = std::uint64_t{1} << 62;
> std::uint64_t add_capped(std::uint64_t a, std::uint64_t b) { return std::min(kCountLimit, a + b); }
>
> class Builder {
>  public:
>   Builder(Scene& scene, JobContext& job, const brep::FaceSetOptions& options)
>       : s_(scene), job_(job), options_(options) {}
>
>   // False: the job was cancelled.
>   bool run() {
>     if (!solids()) return false;
>     const io::Assembly& assembly = s_.import.assembly;
>     s_.components.assign(assembly.components.size(), NodeId{});
>     placed_.assign(assembly.components.size(), 0);
>     order();
>     if (!count()) return true;  // refused, and said so
>
>     for (const std::uint32_t c : order_) component(c);
>     std::vector<NodeId> tops;
>     for (const std::uint32_t r : assembly.roots) {
>       if (r < s_.components.size() && s_.components[r].v != 0) tops.push_back(s_.components[r]);
>     }
>     for (std::size_t p = 0; p < part_nodes_.size(); ++p) {
>       if (part_nodes_[p].v == 0 || part_used_[p]) continue;
>       const io::Part& part = s_.import.parts[p];
>       s_.diagnostics.add(Severity::Warning, "scene.part_not_placed", part.source, 0,
>                          "part \"" + part.name + "\" is used by no component of the assembly",
>                          "it is kept where its own coordinates put it");
>       tops.push_back(part_nodes_[p]);
>     }
>     s_.root = unite(tops, s_.import.file.name);
>     if (s_.root.v == 0) {
>       s_.diagnostics.add(Severity::Warning, "scene.empty", SourceRef{}, 0,
>                          "the import holds no solid", "there is nothing to evaluate");
>       return true;
>     }
>     if (job_.cancelled()) return false;
>     job_.report("compiling the field", 0.9);
>     compile::Compiled compiled = compile::compile(s_.graph, s_.root, resources(s_));
>     for (Diagnostic& d : compiled.diagnostics) s_.diagnostics.add(std::move(d));
>     s_.program = std::move(compiled.program);
>     return true;
>   }
>
>  private:
>   // One FaceSet node per solid, and one node per part.
>   bool solids() {
>     std::size_t total = 0;
>     for (const io::Part& part : s_.import.parts) total += part.model.solids.size();
>     std::size_t done = 0;
>     part_nodes_.assign(s_.import.parts.size(), NodeId{});
>     part_used_.assign(s_.import.parts.size(), false);
>     for (std::size_t p = 0; p < s_.import.parts.size(); ++p) {
>       const io::Part& part = s_.import.parts[p];
>       std::vector<NodeId> nodes;
>       for (std::size_t k = 0; k < part.model.solids.size(); ++k) {
>         if (job_.cancelled()) return false;
>         job_.report("preparing the solids",
>                     0.9 * static_cast<double>(done++) / static_cast<double>(total));
>         SceneSolid solid;
>         solid.part = static_cast<std::uint32_t>(p);
>         solid.solid = static_cast<std::uint32_t>(k);
>         // With the gap of each edge, so that a bound holds only those that matter where it is.
>         solid.set =
>             brep::FaceSet::build(part.model, solid.solid, part.check, s_.diagnostics, options_);
>         const brep::FaceSetInfo& info = solid.set->info();
>         const bool exact =
>             info.bound_only == 0 && info.unbounded == 0 && info.closed && !info.crossing;
>         const std::string& name = part.model.solids[k].name;
>         solid.node = s_.graph.add_face_set(graph::ResourceId{info.id}, exact,
>                                            name.empty() ? part.name : name);
>         nodes.push_back(solid.node);
>         s_.solids.push_back(std::move(solid));
>       }
>       part_nodes_[p] = unite(nodes, part.name);
>     }
>     return true;
>   }
>
>   NodeId unite(const std::vector<NodeId>& inputs, const std::string& name) {
>     if (inputs.empty()) return {};
>     if (inputs.size() == 1) return inputs[0];
>     return s_.graph.add(Kind::Union, std::span<const NodeId>(inputs),
>                         std::span<const graph::Scalar>(), name);
>   }
>
>   const io::Component* at(std::uint32_t c) const {
>     const std::vector<io::Component>& all = s_.import.assembly.components;
>     return c < all.size() ? &all[c] : nullptr;
>   }
>
>   // The components under the roots, every one after the components it uses. Done with a stack
>   // of its own, so that a deep assembly cannot overflow the call stack. An importer promises an
>   // assembly without cycles. Should one arrive all the same, the use that closes it is left out
>   // and reported (scene.bad_occurrence).
>   void order() {
>     const std::vector<io::Component>& all = s_.import.assembly.components;
>     std::vector<std::uint8_t> state(all.size(), 0);  // 0 new, 1 open, 2 done
>     rank_.assign(all.size(), kNoComponent);
>     std::vector<std::pair<std::uint32_t, std::size_t>> stack;
>     for (const std::uint32_t root : s_.import.assembly.roots) {
>       if (root >= all.size() || state[root] != 0) continue;
>       state[root] = 1;
>       stack.emplace_back(root, 0);
>       while (!stack.empty()) {
>         const std::uint32_t c = stack.back().first;
>         const std::size_t k = stack.back().second;
>         if (k == all[c].children.size()) {
>           state[c] = 2;
>           rank_[c] = static_cast<std::uint32_t>(order_.size());
>           order_.push_back(c);
>           stack.pop_back();
>           continue;
>         }
>         ++stack.back().second;
>         const std::uint32_t child = all[c].children[k].component;
>         if (child < all.size() && state[child] == 0) {
>           state[child] = 1;
>           stack.emplace_back(child, 0);
>         }
>       }
>     }
>   }
>
>   // How many placed solids the field would have. A file can make the expanded tree far larger
>   // than itself, and every placed solid is a leaf of the program.
>   bool count() {
>     std::uint64_t total = 0;
>     for (const std::uint32_t c : order_) {
>       const io::Component& component = *at(c);
>       std::uint64_t n = 0;
>       if (component.part >= 0 &&
>           static_cast<std::size_t>(component.part) < s_.import.parts.size()) {
>         n = s_.import.parts[static_cast<std::size_t>(component.part)].model.solids.size();
>       }
>       for (const io::Occurrence& o : component.children) {
>         if (usable(c, o)) n = add_capped(n, placed_[o.component]);
>       }
>       placed_[c] = n;
>     }
>     for (const std::uint32_t r : s_.import.assembly.roots) {
>       if (at(r) != nullptr) total = add_capped(total, placed_[r]);
>     }
>     if (total <= kMaxPlacedSolids) return true;
>     s_.diagnostics.add(
>         Severity::Error, "scene.too_many_placements", SourceRef{}, 0,
>         "the assembly places " +
>             (total >= kCountLimit ? std::string("more than 4e18") : std::to_string(total)) +
>             " solids, and the limit is " + std::to_string(kMaxPlacedSolids),
>         "no field is built for this import");
>     return false;
>   }
>
>   // A use that can be followed: its component was finished before the one that uses it.
>   bool usable(std::uint32_t user, const io::Occurrence& o) const {
>     return o.component < rank_.size() && rank_[o.component] < rank_[user];
>   }
>
>   void component(std::uint32_t c) {
>     const io::Component& component = *at(c);
>     std::vector<NodeId> inputs;
>     if (component.part >= 0 && static_cast<std::size_t>(component.part) < part_nodes_.size()) {
>       const std::size_t p = static_cast<std::size_t>(component.part);
>       part_used_[p] = true;
>       if (part_nodes_[p].v != 0) inputs.push_back(part_nodes_[p]);
>     }
>     for (std::size_t k = 0; k < component.children.size(); ++k) {
>       const io::Occurrence& o = component.children[k];
>       if (!usable(c, o)) {
>         s_.diagnostics.add(
>             Severity::Error, "scene.bad_occurrence", o.source, 0,
>             "occurrence \"" + o.name + "\" in component \"" + component.name +
>                 (o.component < rank_.size() ? "\" uses a component that contains it"
>                                             : "\" names a component that does not exist"),
>             "this use is left out of the field");
>         continue;
>       }
>       if (s_.components[o.component].v == 0) continue;  // nothing to place
>       const Frame3& f = o.to_parent;
>       const graph::Scalar frame[12] = {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z,
>                                        f.y.x,      f.y.y,      f.y.z,      f.z.x, f.z.y, f.z.z};
>       const NodeId child = s_.components[o.component];
>       const NodeId placed =
>           s_.graph.add(Kind::Transform, std::span<const NodeId>(&child, 1), frame, o.name);
>       s_.occurrences.push_back({placed, c, static_cast<std::uint32_t>(k)});
>       inputs.push_back(placed);
>     }
>     s_.components[c] = unite(inputs, component.name);
>   }
>
>   Scene& s_;
>   JobContext& job_;
>   brep::FaceSetOptions options_;
>   std::vector<NodeId> part_nodes_;  // per part. v == 0: it has no solid
>   std::vector<bool> part_used_;
>   std::vector<std::uint32_t> order_;
>   std::vector<std::uint32_t> rank_;  // per component: its place in order_
>   std::vector<std::uint64_t> placed_;
> };
>
> }  // namespace
>
> std::shared_ptr<const Scene> build_scene(io::ImportResult import, JobContext& job,
>                                          const brep::FaceSetOptions& options) {
>   auto scene = std::make_shared<Scene>();
>   scene->import = std::move(import);
>   Builder builder(*scene, job, options);
>   if (!builder.run()) return nullptr;
>   return scene;
> }
>
> std::shared_ptr<const Scene> shape_scene(std::string_view text, std::string name, JobContext& job,
>                                          unsigned threads) {
>   auto scene = std::make_shared<Scene>();
>   scene->import.file.name = std::move(name);
>   scene->import.file.format = "fieldgeom shape";
>   scene->import.file.bytes = text.size();
>   job.report("reading the shape", 0.0);
>   graph::Shape shape;
>   if (!graph::from_json(text, shape, scene->diagnostics)) {
>     return scene;  // no field, and the diagnostics say why
>   }
>   scene->import.file.complete = true;
>   scene->graph = std::move(shape.graph);
>   scene->root = shape.root;
>   scene->features = std::move(shape.features);
>   if (job.cancelled()) return nullptr;
>   job.report("compiling the field", 0.5);
>   compile::Compiled compiled = compile::compile(scene->graph, scene->root);
>   for (Diagnostic& d : compiled.diagnostics) scene->diagnostics.add(std::move(d));
>   scene->program = std::move(compiled.program);
>   if (scene->program == nullptr) return scene;
>   scene->faces = std::make_shared<const DesignFaces>(scene->program, threads);
>   return scene;
> }
>
> std::shared_ptr<const Scene> changed(const Scene& scene, std::span<const NewSize> sizes,
>                                      std::string& why) {
>   if (scene.faces == nullptr) {
>     why = "only a design has parameters";
>     return nullptr;
>   }
>   graph::Shape shape{scene.graph, scene.root, scene.features};
>   std::vector<graph::Command> commands;
>   for (const NewSize& size : sizes) {
>     const graph::Param* param = nullptr;
>     for (const graph::Param& p : shape.graph.params()) {
>       if (p.name != size.name) continue;
>       if (param != nullptr) {
>         why = "the design has more than one parameter \"" + size.name + "\"";
>         return nullptr;
>       }
>       param = &p;
>     }
>     if (param == nullptr) {
>       why = "the design has no parameter \"" + size.name + "\"";
>       return nullptr;
>     }
>     commands.push_back(graph::SetParam{param->id, size.value});
>   }
>   Diagnostics found;
>   const auto said = [&found, &why](const char* otherwise) {
>     why = found.items().empty() ? otherwise : found.items()[0].message;
>   };
>   if (!graph::apply(shape, commands, found)) {
>     said("the change was refused");
>     return nullptr;
>   }
>   compile::Compiled compiled = compile::compile(shape.graph, shape.root);
>   if (compiled.program == nullptr) {
>     for (Diagnostic& d : compiled.diagnostics) found.add(std::move(d));
>     said("the changed design has no field");
>     return nullptr;
>   }
>   auto out = std::make_shared<Scene>();
>   out->import.file = scene.import.file;
>   out->graph = std::move(shape.graph);
>   out->root = shape.root;
>   out->features = std::move(shape.features);
>   for (Diagnostic& d : compiled.diagnostics) out->diagnostics.add(std::move(d));
>   out->program = std::move(compiled.program);
>   out->faces = std::make_shared<const DesignFaces>(out->program, scene.faces->threads(),
>                                                    scene.faces->memory());
>   return out;
> }
>
> DesignFaces::DesignFaces(std::shared_ptr<const compile::Program> design, unsigned threads,
>                          std::shared_ptr<boundary::Memory> memory)
>     : design_(std::move(design)),
>       threads_(threads),
>       memory_(memory != nullptr ? std::move(memory) : std::make_shared<boundary::Memory>()) {}
>
> const std::shared_ptr<const compile::Program>& DesignFaces::get() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   if (!tried_) {
>     boundary::Table table = boundary::build(*design_, threads_, memory_.get());
>     made_ = std::move(table.program);
>     model_ = made_ != nullptr ? std::move(table.model) : nullptr;
>     why_ = made_ != nullptr ? "" : std::move(table.why);
>     tried_ = true;
>   }
>   return made_;
> }
> std::shared_ptr<const brep::Model> DesignFaces::model() const {
>   get();
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return model_;
> }
> bool DesignFaces::whole() const {
>   const std::shared_ptr<const compile::Program>& made = get();
>   if (made == nullptr) return false;
>   const brep::FaceSetInfo& info = made->face_sets.at(0)->info();
>   return info.exact == info.faces;
> }
> std::string DesignFaces::failed() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return tried_ && made_ == nullptr ? why_ : "";
> }
> bool DesignFaces::asked() const {
>   const std::lock_guard<std::mutex> lock(mutex_);
>   return tried_;
> }
> void Scene::no_faces(Diagnostics& out) const {
>   const std::string why = faces != nullptr ? faces->failed() : "";
>   if (why.empty()) return;
>   out.add(Severity::Info, "scene.no_faces", {}, 0,
>           "the faces of the design were not worked out: " + why,
>           "near edges a distance can be too small, and is then marked as a bound");
> }
>
> compile::Resources resources(const Scene& scene) {
>   auto sets = std::make_shared<std::map<Digest, std::shared_ptr<const brep::FaceSet>>>();
>   for (const SceneSolid& solid : scene.solids) sets->emplace(solid.set->info().id, solid.set);
>   return [sets](const graph::ResourceId& id) {
>     const auto found = sets->find(id.hash);
>     return found == sets->end() ? std::shared_ptr<const brep::FaceSet>() : found->second;
>   };
> }
>
> PatchInfo describe(const Scene& scene, const eval::PatchId& patch) {
>   PatchInfo out;
>   // Nodes are numbered in the order they were made, so both tables are sorted by node.
>   const auto solid =
>       std::lower_bound(scene.solids.begin(), scene.solids.end(), patch.node(),
>                        [](const SceneSolid& s, std::uint64_t node) { return s.node.v < node; });
>   if (solid == scene.solids.end() || solid->node.v != patch.node()) return out;
>   if (scene.program == nullptr || patch.instance() >= scene.program->instances.size()) return out;
>   for (const NodeId above : scene.program->instances[patch.instance()].path) {
>     const auto o =
>         std::lower_bound(scene.occurrences.begin(), scene.occurrences.end(), above,
>                          [](const SceneOccurrence& a, NodeId node) { return a.node < node; });
>     if (o == scene.occurrences.end() || o->node != above) return PatchInfo{};
>     out.path.push_back(static_cast<std::uint32_t>(o - scene.occurrences.begin()));
>   }
>   out.known = true;
>   out.part = solid->part;
>   out.solid = solid->solid;
>   out.face = patch.face();
>   out.has_face = patch.face() < scene.import.parts[out.part].model.faces.size();
>   out.root = kNoComponent;
>   if (!out.path.empty()) {
>     out.root = scene.occurrences[out.path[0]].parent;
>   } else {
>     const io::Assembly& assembly = scene.import.assembly;
>     for (const std::uint32_t r : assembly.roots) {
>       if (r < assembly.components.size() &&
>           assembly.components[r].part == static_cast<std::int32_t>(out.part)) {
>         out.root = r;
>         break;
>       }
>     }
>   }
>   return out;
> }
>
> const io::Occurrence& occurrence(const Scene& scene, std::uint32_t index) {
>   const SceneOccurrence& o = scene.occurrences.at(index);
>   return scene.import.assembly.components.at(o.parent).children.at(o.child);
> }
>
> std::string path_text(const Scene& scene, const PatchInfo& info) {
>   std::string out;
>   for (const std::uint32_t index : info.path) {
>     const io::Occurrence& o = occurrence(scene, index);
>     if (!out.empty()) out += '/';
>     out += o.name.empty() ? "#" + std::to_string(o.source.entity_id) : o.name;
>   }
>   return out;
> }
>
> void patch_json(const eval::PatchId& patch, JsonWriter& w) {
>   const char* role = role_name(patch.role());
>   w.begin_object(true);
>   w.key("id").text(to_text(patch));
>   w.key("role").text(role != nullptr ? role : "");
>   w.key("op_id").count(patch.op_id());
>   w.key("parent_a").count(patch.parent_a());
>   w.key("parent_b").count(patch.parent_b());
>   w.end_object();
> }
>
> std::optional<eval::PatchId> patch_from_json(const JsonValue& value) {
>   if (value.type != JsonValue::Type::Object) return std::nullopt;
>   const JsonValue* id = value.get("id");
>   if (id == nullptr || id->type != JsonValue::Type::String) return std::nullopt;
>   const std::optional<eval::PatchId> patch = patch_from_text(id->text);
>   if (!patch.has_value()) return std::nullopt;
>   const auto agrees = [&](std::string_view name, std::uint64_t is) {
>     const JsonValue* v = value.get(name);
>     return v == nullptr || (v->type == JsonValue::Type::Number && v->is_count && v->count == is);
>   };
>   if (const JsonValue* role = value.get("role")) {
>     if (role->type != JsonValue::Type::String || role->text != role_name(patch->role())) {
>       return std::nullopt;
>     }
>   }
>   if (!agrees("op_id", patch->op_id()) || !agrees("parent_a", patch->parent_a()) ||
>       !agrees("parent_b", patch->parent_b())) {
>     return std::nullopt;
>   }
>   return patch;
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[Builder_4]] - `contains` [EXTRACTED]
- [[DesignFacesDesignFaces()]] - `contains` [EXTRACTED]
- [[DesignFacesasked()]] - `contains` [EXTRACTED]
- [[DesignFacesfailed()]] - `contains` [EXTRACTED]
- [[DesignFacesget()]] - `contains` [EXTRACTED]
- [[DesignFacesmodel()]] - `contains` [EXTRACTED]
- [[DesignFaceswhole()]] - `contains` [EXTRACTED]
- [[Sceneno_faces()]] - `contains` [EXTRACTED]
- [[add_capped()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[build_scene()]] - `contains` [EXTRACTED]
- [[changed()]] - `contains` [EXTRACTED]
- [[describe()_3]] - `contains` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[map_16]] - `imports` [EXTRACTED]
- [[occurrence()]] - `contains` [EXTRACTED]
- [[patch_from_json()]] - `contains` [EXTRACTED]
- [[patch_json()_1]] - `contains` [EXTRACTED]
- [[path_text()]] - `contains` [EXTRACTED]
- [[resources()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[shape_scene()]] - `contains` [EXTRACTED]
- [[span_37]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344