---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# features.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/features.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp) · 394 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-05 · `6e7df464a` · fg: the features command, --set, and the feature in probe's answer

> [!abstract]- Full source (394 lines)
> ```cpp
> #include "features_command.h"
>
> #include <algorithm>
> #include <charconv>
> #include <map>
> #include <memory>
>
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/core/json.h"
> #include "fieldgeom/feature/check.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/shape.h"
> #include "model.h"
>
> namespace fg::cli {
> namespace {
>
> const char* const kFeaturesUsage =
>     "usage:\n"
>     "  fg features <file> [--set <name>=<value>]... [--json]\n"
>     "For an imported part it also lists the round features that are recognised on it: holes,\n"
>     "countersinks, bosses and pins, each recognized, ambiguous or unsupported with the reason.\n";
>
> std::string text_of(double v) {
>   char buffer[40];
>   const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
>   return std::string(buffer, end);
> }
>
> std::string count_of(std::size_t n, const char* one) {
>   return std::to_string(n) + " " + one + (n == 1 ? "" : "s");
> }
>
> // A label in front of a line of a feature, as wide as the widest of the fixed ones.
> std::string label(std::string_view text) {
>   std::string out = "      " + std::string(text);
>   out.resize(std::max<std::size_t>(out.size() + 1, 15), ' ');
>   return out;
> }
>
> std::string node_text(const graph::Graph& g, graph::NodeId id) {
>   const graph::Node* n = g.find(id);
>   if (n == nullptr) return "node #" + std::to_string(id.v) + ", which was deleted";
>   return std::string(graph::kind_name(n->kind)) + " #" + std::to_string(id.v) +
>          (n->name.empty() ? "" : " \"" + n->name + "\"");
> }
> std::string face_text(const graph::Graph& g, const graph::FaceOrigin& f) {
>   return "face " + std::to_string(f.face) + " of " + node_text(g, f.node);
> }
> std::string feature_text(const graph::Features& all, graph::FeatureId id) {
>   const graph::Feature* f = all.find(id);
>   if (f == nullptr) return "feature #" + std::to_string(id.v) + ", which does not exist";
>   return "#" + std::to_string(id.v) + (f->name.empty() ? "" : " \"" + f->name + "\"");
> }
>
> // What the samples of one named face showed, in words.
> std::string finding(const feature::FaceCheck& c) {
>   if (!c.resolved) return "not looked at";
>   if (!c.checked) return "could not be looked at";
>   const std::string points = " of " + std::to_string(c.samples) + " points";
>   switch (c.expect) {
>     case graph::Expect::Ring:
>       if (c.sectors_shown == 0) return "shows nowhere";
>       return (c.sectors_shown == c.sectors ? "all the way round (" : "open (shows on ") +
>              std::to_string(c.sectors_shown) + " of " + std::to_string(c.sectors) + " sectors)";
>     case graph::Expect::Some:
>       if (c.shown != 0) return "shows (" + std::to_string(c.shown) + points + ")";
>       if (c.covered != 0)
>         return "lies where another face lies (" + std::to_string(c.covered) + points + ")";
>       return "shows nowhere";
>     case graph::Expect::None:
>       return (c.shown + c.covered == 0 ? "an opening (" : "closed (") +
>              std::to_string(c.shown + c.covered) + points + " on the part)";
>   }
>   return "";
> }
>
> std::string spaced(std::string_view name) {
>   std::string out(name);
>   std::replace(out.begin(), out.end(), '_', ' ');
>   return out;
> }
> std::string joined(std::string_view name) {
>   std::string out(name);
>   std::replace(out.begin(), out.end(), ' ', '_');
>   return out;
> }
> const char* expect_key(graph::Expect e) {
>   switch (e) {
>     case graph::Expect::Some:
>       return "some";
>     case graph::Expect::Ring:
>       return "ring";
>     case graph::Expect::None:
>       return "none";
>   }
>   return "";
> }
>
> struct Report {
>   const api::Scene& scene;
>   const graph::Shape& shape;
>   const std::vector<std::string>& edits;
>   std::vector<feature::Status> states;
>   bool counted = false;  // the surfaces: only a shape with a field has any to count
>   feature::Coverage coverage;
>   graph::ReferenceCount references;
>   // An import with a field: its round features (fieldgeom/feature/recognise.h). Null otherwise.
>   std::shared_ptr<api::Document> document;
> };
>
> std::string point_text(const Vec3& p) {
>   return "(" + text_of(p.x) + ", " + text_of(p.y) + ", " + text_of(p.z) + ")";
> }
>
> // The round features of an imported part, one line each.
> void write_round(const api::Document& document, std::string& out) {
>   const std::vector<api::RoundEntry> list = document.round_features();
>   std::size_t by_state[3] = {0, 0, 0};
>   for (const api::RoundEntry& e : list) ++by_state[static_cast<std::size_t>(e.feature.state)];
>   out += "round features of the imported solids: " + std::to_string(list.size()) + ", " +
>          std::to_string(by_state[0]) + " recognized, " + std::to_string(by_state[1]) +
>          " ambiguous, " + std::to_string(by_state[2]) + " unsupported\n";
>   for (const api::RoundEntry& e : list) {
>     const feature::RoundFeature& f = e.feature;
>     out += "  solid " + std::to_string(e.solid) + " #" + std::to_string(e.index) + " " +
>            std::string(feature::round_kind_name(f.kind)) + ", " +
>            std::string(feature::recognition_name(f.state)) + ": radius " + text_of(f.radius) +
>            (f.radius_to != f.radius ? " to " + text_of(f.radius_to) : "") + ", from " +
>            point_text(f.from) + " to " + point_text(f.to) +
>            (f.kind == feature::RoundKind::Hole ? (f.through ? ", through" : ", blind") : "") + "\n";
>     if (!f.reason.empty()) out += label("why") + f.reason + "\n";
>   }
> }
>
> void write_text(const Report& r, std::string& out) {
>   const graph::Graph& g = r.shape.graph;
>   const graph::Features& all = r.shape.features;
>   out += r.scene.import.file.name + ": " + count_of(all.list.size(), "feature") + ", " +
>          count_of(all.datums.size(), "datum") + ", " + count_of(g.params().size(), "parameter") +
>          "\n";
>   for (const std::string& edit : r.edits) out += edit + "\n";
>   if (!g.params().empty()) out += "parameters\n";
>   for (const graph::Param& p : g.params()) {
>     out += "  #" + std::to_string(p.id.v) + " \"" + p.name + "\" = " + text_of(p.value) + "\n";
>   }
>   if (!all.list.empty()) out += "features\n";
>   for (std::size_t i = 0; i < all.list.size(); ++i) {
>     const graph::Feature& f = all.list[i];
>     const feature::Status& s = r.states[i];
>     out += "  " + feature_text(all, f.id) + ", " + f.kind + ": " +
>            std::string(feature::state_name(s.state)) + "\n";
>     if (s.state != feature::State::Ok) {
>       out += label("what") + s.what + "\n";
>       out += label("where") + s.where + "\n";
>       out += label("remedy") + s.remedy + "\n";
>     }
>     if (!f.note.empty()) out += label("note") + f.note + "\n";
>     for (const feature::FaceCheck& c : s.faces) {
>       out += label(c.name.role + (c.name.number == 1 ? "" : " " + std::to_string(c.name.number))) +
>              face_text(g, c.name.origin) + ": " + finding(c) + "\n";
>     }
>     for (const graph::FaceRef& ref : f.inputs) {
>       const graph::Resolved found = graph::resolve(all, g, ref);
>       out += "      placed on " + std::string(ref.number == 0 ? "every " : "") + "\"" + ref.role +
>              "\"" + (ref.number > 1 ? " " + std::to_string(ref.number) : "") + " of " +
>              feature_text(all, ref.feature) + ": " +
>              (found.how == graph::Found::ByName ? "found " : "") +
>              std::string(graph::found_name(found.how)) + "\n";
>     }
>     for (const graph::Relation& rel : f.relations) {
>       out += "      " + spaced(graph::relation_name(rel.kind)) + " " + feature_text(all, rel.to) +
>              "\n";
>     }
>   }
>   if (!all.datums.empty()) out += "datums\n";
>   for (const graph::Datum& d : all.datums) {
>     out += "  #" + std::to_string(d.id.v) + (d.name.empty() ? "" : " \"" + d.name + "\"") + ", " +
>            std::string(graph::datum_name(d.kind)) + ":";
>     for (const graph::Scalar& s : d.args) out += " " + text_of(g.value(s));
>     out += "\n";
>   }
>   if (r.counted) {
>     const std::size_t in = r.coverage.in_features.size();
>     const std::size_t not_in = r.coverage.unrecognised.size();
>     out += "surfaces: " + std::to_string(in + not_in) + ", " + std::to_string(in) +
>            " in a feature, " + std::to_string(not_in) + " unrecognised\n";
>     // The unrecognised ones by node, in the order of the nodes.
>     std::map<std::uint64_t, std::vector<std::uint32_t>> by_node;
>     for (const auto& f : r.coverage.unrecognised) by_node[f.face.node.v].push_back(f.face.face);
>     for (const auto& [node, faces] : by_node) {
>       out += "  unrecognised: " + count_of(faces.size(), "face") + " of " +
>              node_text(g, graph::NodeId{node});
>       if (faces.size() <= 12) {
>         out += " (";
>         for (std::size_t k = 0; k < faces.size(); ++k) {
>           out += (k == 0 ? "" : " ") + std::to_string(faces[k]);
>         }
>         out += ")";
>       }
>       out += "\n";
>     }
>   } else {
>     out += "surfaces: not counted, the shape has no field\n";
>   }
>   if (r.document != nullptr && !r.document->design()) write_round(*r.document, out);
>   const graph::ReferenceCount& n = r.references;
>   out += "references: " + std::to_string(n.total()) + ", " + std::to_string(n.by_name) +
>          " by name, " + std::to_string(n.waiting) + " waiting, " + std::to_string(n.missing) +
>          " missing, " + std::to_string(n.not_found) + " not found\n";
> }
>
> void write_json(const Report& r, std::string& out) {
>   const graph::Graph& g = r.shape.graph;
>   const graph::Features& all = r.shape.features;
>   JsonWriter w;
>   w.begin_object();
>   w.key("file").text(r.scene.import.file.name);
>   w.key("edits").begin_array();
>   for (const std::string& edit : r.edits) w.text(edit);
>   w.end_array();
>   w.key("parameters").begin_array();
>   for (const graph::Param& p : g.params()) {
>     w.begin_object(true);
>     w.key("id").count(p.id.v).key("name").text(p.name).key("value").number(p.value);
>     w.end_object();
>   }
>   w.end_array();
>   w.key("features").begin_array();
>   for (std::size_t i = 0; i < all.list.size(); ++i) {
>     const graph::Feature& f = all.list[i];
>     const feature::Status& s = r.states[i];
>     w.begin_object(true);
>     w.key("id").count(f.id.v).key("name").text(f.name).key("kind").text(f.kind);
>     w.key("state").text(joined(feature::state_name(s.state)));
>     w.key("what").text(s.what).key("where").text(s.where).key("remedy").text(s.remedy);
>     w.key("note").text(f.note).key("suppressed").flag(f.suppressed);
>     w.key("makers").begin_array(true);
>     for (const graph::NodeId maker : f.makers) w.count(maker.v);
>     w.end_array();
>     w.key("faces").begin_array(true);
>     for (const feature::FaceCheck& c : s.faces) {
>       w.begin_object(true);
>       w.key("role").text(c.name.role).key("number").count(c.name.number);
>       w.key("node").count(c.name.origin.node.v).key("face").count(c.name.origin.face);
>       w.key("expect").text(expect_key(c.expect));
>       w.key("resolved").flag(c.resolved).key("checked").flag(c.checked);
>       w.key("samples").count(c.samples).key("shown").count(c.shown);
>       w.key("covered").count(c.covered).key("bound_only").count(c.bound_only);
>       w.key("sectors").count(c.sectors).key("sectors_shown").count(c.sectors_shown);
>       w.end_object();
>     }
>     w.end_array();
>     w.key("inputs").begin_array(true);
>     for (const graph::FaceRef& ref : f.inputs) {
>       w.begin_object(true);
>       w.key("feature").count(ref.feature.v).key("role").text(ref.role);
>       w.key("number").count(ref.number);
>       w.key("found").text(joined(graph::found_name(graph::resolve(all, g, ref).how)));
>       w.end_object();
>     }
>     w.end_array();
>     w.key("relations").begin_array(true);
>     for (const graph::Relation& rel : f.relations) {
>       w.begin_object(true);
>       w.key("kind").text(graph::relation_name(rel.kind)).key("to").count(rel.to.v);
>       w.end_object();
>     }
>     w.end_array();
>     w.end_object();
>   }
>   w.end_array();
>   w.key("datums").begin_array();
>   for (const graph::Datum& d : all.datums) {
>     w.begin_object(true);
>     w.key("id").count(d.id.v).key("name").text(d.name).key("kind").text(graph::datum_name(d.kind));
>     w.key("values").begin_array(true);
>     for (const graph::Scalar& s : d.args) w.number(g.value(s));
>     w.end_array();
>     w.end_object();
>   }
>   w.end_array();
>   if (r.counted) {
>     w.key("surfaces").begin_object(true);
>     w.key("total").count(r.coverage.in_features.size() + r.coverage.unrecognised.size());
>     w.key("in_features").count(r.coverage.in_features.size());
>     w.key("unrecognised").begin_array(true);
>     for (const auto& f : r.coverage.unrecognised) {
>       w.begin_object(true);
>       w.key("node").count(f.face.node.v).key("face").count(f.face.face);
>       w.end_object();
>     }
>     w.end_array();
>     w.end_object();
>   }
>   w.key("references").begin_object(true);
>   w.key("total").count(r.references.total()).key("by_name").count(r.references.by_name);
>   w.key("waiting").count(r.references.waiting).key("missing").count(r.references.missing);
>   w.key("not_found").count(r.references.not_found);
>   w.end_object();
>   // Round features are recognised on imported solids: a design has none to list.
>   if (r.document != nullptr && !r.document->design()) {
>     w.key("round");
>     r.document->write_round_features(w);
>   }
>   w.end_object();
>   out += w.take();
> }
>
> // What both forms of the answer are written from. `document`: the open model with its edits,
> // when the caller has one. Null: an import with a field gets one of its own, as it was read.
> Report report_of(const std::shared_ptr<const api::Scene>& held, const graph::Shape& shape,
>                  const std::vector<std::string>& edits,
>                  const std::shared_ptr<api::Document>& document) {
>   const api::Scene& scene = *held;
>   Report report{scene,
>                 shape,
>                 edits,
>                 feature::check(shape, scene.program.get()),
>                 false,
>                 {},
>                 graph::count_references(shape.features, shape.graph),
>                 document};
>   if (scene.program != nullptr && scene.faces == nullptr && !scene.solids.empty() &&
>       report.document == nullptr) {
>     report.document = api::Document::open(held);
>   }
>   if (scene.program != nullptr) {
>     report.counted = true;
>     report.coverage = feature::coverage(shape, *scene.program);
>   }
>   return report;
> }
>
> }  // namespace
>
> void features_json(const std::shared_ptr<const api::Scene>& scene,
>                    const std::shared_ptr<api::Document>& document, std::string& out) {
>   const graph::Shape shape{scene->graph, scene->root, scene->features};
>   const std::vector<std::string> no_edits;
>   write_json(report_of(scene, shape, no_edits, document), out);
> }
>
> int features(const std::vector<std::string>& args, std::string& out, std::string& err) {
>   const auto usage = [&](const std::string& why) {
>     err += "fg features: " + why + "\n" + kFeaturesUsage + kSetUsage;
>     return 1;
>   };
>   std::string file;
>   std::vector<std::string> sets;
>   bool json = false;
>   for (std::size_t i = 1; i < args.size(); ++i) {
>     if (args[i] == "--json") {
>       json = true;
>     } else if (args[i] == "--set") {
>       if (i + 1 == args.size()) return usage("--set takes name=value");
>       sets.push_back(args[++i]);
>     } else if (file.empty() && !args[i].starts_with("--")) {
>       file = args[i];
>     } else {
>       return usage("unexpected \"" + args[i] + "\"");
>     }
>   }
>   if (file.empty()) return usage("no file given");
>
>   const auto engine = api::Engine::create();
>   const Model model = load_model(*engine, file, sets, "fg features", err);
>   if (model.scene == nullptr) return 1;
>   const api::Scene& scene = *model.scene;
>   for (const Diagnostic& d : scene.diagnostics.items()) {
>     if (d.severity != Severity::Info) {
>       err += std::string("fg features: ") + to_string(d.severity) + " " + d.code + ": " +
>              d.message + (d.effect.empty() ? "" : " (" + d.effect + ")") + "\n";
>     }
>   }
>
>   const graph::Shape shape{scene.graph, scene.root, scene.features};
>   const Report report = report_of(model.scene, shape, model.edits, nullptr);
>   if (json) {
>     write_json(report, out);
>   } else {
>     write_text(report, out);
>   }
>   bool wrong = scene.import.diagnostics.has_errors() || scene.diagnostics.has_errors();
>   for (const feature::Status& s : report.states) {
>     wrong = wrong || s.state == feature::State::Changed || s.state == feature::State::Broken ||
>             s.state == feature::State::Missing;
>   }
>   return wrong ? 2 : 0;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Report]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[count_of()]] - `contains` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[expect_key()]] - `contains` [EXTRACTED]
- [[face_text()_1]] - `contains` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[feature_text()]] - `contains` [EXTRACTED]
- [[features()]] - `contains` [EXTRACTED]
- [[features_command.h]] - `imports` [EXTRACTED]
- [[features_json()]] - `contains` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[finding()]] - `contains` [EXTRACTED]
- [[joined()]] - `contains` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[label()_1]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[node_text()_1]] - `contains` [EXTRACTED]
- [[point_text()_1]] - `contains` [EXTRACTED]
- [[report_of()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[spaced()]] - `contains` [EXTRACTED]
- [[text_of()_5]] - `contains` [EXTRACTED]
- [[write_json()_3]] - `contains` [EXTRACTED]
- [[write_round()]] - `contains` [EXTRACTED]
- [[write_text()_2]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53