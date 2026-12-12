---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# graph.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/graph/graph.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp) · 458 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-05 · `b303582da` · feature layer: features over the graph, edits as commands, a state for every feature
- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly
- 2026-12-05 · `563f9c527` · graph: the field graph with distance classes and validation

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (458 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/graph/graph.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <map>
>
> namespace fg::graph {
> namespace {
>
> struct KindInfo {
>   std::string_view name;
>   int min_inputs;
>   int max_inputs;  // -1: any number
>   int args;        // -1: Transform, which takes 3 or 12
>   bool supported;
> };
> constexpr KindInfo kInfo[kKindCount] = {
>     {"plane", 0, 0, 4, true},      {"sphere", 0, 0, 1, true},        {"box", 0, 0, 3, true},
>     {"cylinder", 0, 0, 2, true},   {"capsule", 0, 0, 2, true},       {"cone", 0, 0, 3, true},
>     {"torus", 0, 0, 2, true},      {"profile2d", 0, 0, 0, false},    {"revolve", 1, 1, 0, false},
>     {"face_set", 0, 0, 1, true},   {"transform", 1, 1, -1, true},    {"scale", 1, 1, 1, true},
>     {"union", 1, -1, 0, true},     {"intersection", 1, -1, 0, true}, {"difference", 2, -1, 0, true},
>     {"complement", 1, 1, 0, true}, {"offset", 1, 1, 1, true},        {"sweep", 0, 0, 0, true},
> };
> const KindInfo& info(Kind k) { return kInfo[static_cast<int>(k)]; }
>
> bool is_boolean(Kind k) {
>   return k == Kind::Union || k == Kind::Intersection || k == Kind::Difference;
> }
>
> // What a node that cannot be used promises: nothing.
> DistanceClass no_promise() {
>   return {DistanceKind::Unknown, DistanceKind::Unknown, std::numeric_limits<double>::infinity(),
>           false};
> }
>
> std::string describe(const Node& n) {
>   std::string s = std::string(kind_name(n.kind)) + " #" + std::to_string(n.id.v);
>   if (!n.name.empty()) {
>     s += " \"" + n.name + "\"";
>   }
>   return s;
> }
>
> Diagnostic error(const Node& n, std::string_view code, std::string message, std::string effect) {
>   Diagnostic d;
>   d.severity = Severity::Error;
>   d.code = std::string(code);
>   d.entity_id = n.id.v;
>   d.entity_type = std::string(kind_name(n.kind));
>   d.message = std::move(message);
>   d.effect = std::move(effect);
>   return d;
> }
>
> // What is wrong with this node taken by itself: its kind, how many inputs and numbers it has,
> // and the numbers. Empty when nothing is.
> std::vector<Diagnostic> check_node(const Graph& g, const Node& n) {
>   std::vector<Diagnostic> out;
>   const KindInfo& k = info(n.kind);
>   const std::string who = describe(n);
>   if (!k.supported) {
>     out.push_back(error(n, "graph.unsupported", who + ": this kind of node is not accepted yet",
>                         "The shape cannot be built."));
>     return out;
>   }
>   const int inputs = static_cast<int>(n.inputs.size());
>   if (inputs < k.min_inputs || (k.max_inputs >= 0 && inputs > k.max_inputs)) {
>     const std::string wanted =
>         k.max_inputs < 0 ? std::to_string(k.min_inputs) + " or more" : std::to_string(k.min_inputs);
>     out.push_back(error(n, "graph.inputs",
>                         who + ": takes " + wanted + " input(s), but has " + std::to_string(inputs),
>                         "The shape cannot be built."));
>   }
>   const int args = static_cast<int>(n.args.size());
>   const bool args_ok = k.args < 0 ? (args == 3 || args == 12) : args == k.args;
>   if (!args_ok) {
>     const std::string wanted = k.args < 0 ? "3 or 12" : std::to_string(k.args);
>     out.push_back(error(n, "graph.args",
>                         who + ": takes " + wanted + " number(s), but has " + std::to_string(args),
>                         "The shape cannot be built."));
>   }
>   for (const Scalar& s : n.args) {
>     if (const ParamId* p = std::get_if<ParamId>(&s); p != nullptr && g.find_param(*p) == nullptr) {
>       out.push_back(
>           error(n, "graph.missing_param",
>                 who + ": uses parameter #" + std::to_string(p->v) + ", which does not exist",
>                 "The shape cannot be built."));
>     } else if (!std::isfinite(g.value(s))) {
>       out.push_back(error(n, "graph.not_finite", who + ": one of its numbers is not finite",
>                           "The shape cannot be built."));
>     }
>   }
>   const std::size_t resources = (n.kind == Kind::FaceSet || n.kind == Kind::Sweep) ? 1 : 0;
>   if (n.resources.size() != resources) {
>     out.push_back(error(n, "graph.resources",
>                         who + ": takes " + std::to_string(resources) + " resource(s), but has " +
>                             std::to_string(n.resources.size()),
>                         "The shape cannot be built."));
>   }
>   if (n.kind == Kind::Scale && out.empty() && !(g.value(n.args[0]) > 0.0)) {
>     out.push_back(error(n, "graph.scale", who + ": the factor must be greater than 0",
>                         "The shape cannot be built."));
>   }
>   return out;
> }
>
> class Classifier {
>  public:
>   explicit Classifier(const Graph& g) : g_(g) {}
>
>   DistanceClass of(NodeId id) {
>     if (const auto it = memo_.find(id.v); it != memo_.end()) {
>       return it->second;
>     }
>     memo_[id.v] = no_promise();  // what a node sees if it is its own input
>     const Node* n = g_.find(id);
>     const DistanceClass c = (n == nullptr || !check_node(g_, *n).empty()) ? no_promise() : rule(*n);
>     memo_[id.v] = c;
>     return c;
>   }
>
>  private:
>   DistanceClass rule(const Node& n) {
>     const std::vector<NodeId> in = is_boolean(n.kind) ? g_.active_inputs(n) : n.inputs;
>     switch (n.kind) {
>       case Kind::Plane:
>       case Kind::Sphere:
>       case Kind::Box:
>       case Kind::Cylinder:
>       case Kind::Capsule:
>       case Kind::Cone:
>       case Kind::Torus:
>         return {};
>       case Kind::FaceSet:
>         if (g_.value(n.args[0]) != 0.0) {
>           return {};
>         }
>         return {DistanceKind::LowerBound, DistanceKind::LowerBound, 1.0, false};
>       case Kind::Transform:
>       case Kind::Scale:
>         return input(n, 0);
>       case Kind::Complement:
>         return swapped(input(n, 0));
>       case Kind::Union:
>       case Kind::Intersection:
>       case Kind::Difference: {
>         if (in.empty() || (n.kind == Kind::Difference && in[0] != n.inputs[0])) {
>           return no_promise();
>         }
>         // An intersection is the complement of the union of the complements, and A - B - C is
>         // A intersected with the complements of B and C. A complement swaps the two sides.
>         std::vector<DistanceClass> parts;
>         for (std::size_t i = 0; i < in.size(); ++i) {
>           const DistanceClass c = of(in[i]);
>           const bool as_is = n.kind == Kind::Union || (n.kind == Kind::Difference && i > 0);
>           parts.push_back(as_is ? c : swapped(c));
>         }
>         const DistanceClass u = union_of(parts);
>         return n.kind == Kind::Union ? u : swapped(u);
>       }
>       case Kind::Offset:
>         return offset(input(n, 0), g_.value(n.args[0]));
>       case Kind::Sweep:
>         // Outside, the least distance over the moves is the distance. Inside it is the depth in
>         // the tool at one place, which the swept solid may exceed.
>         return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
>       case Kind::Profile2D:
>       case Kind::Revolve:
>         break;
>     }
>     return no_promise();
>   }
>
>   DistanceClass input(const Node& n, std::size_t i) {
>     const Node* child = g_.find(n.inputs[i]);
>     return (child == nullptr || child->suppressed) ? no_promise() : of(n.inputs[i]);
>   }
>   static DistanceClass swapped(const DistanceClass& c) {
>     return {c.inside, c.outside, c.lipschitz, c.complete};
>   }
>   // What a union (min) of fields with these classes promises. Outside, the smaller distance is
>   // the distance. Inside, min only gives the deeper penetration, which is a lower bound at best.
>   static DistanceClass union_of(const std::vector<DistanceClass>& parts) {
>     DistanceClass out = parts[0];
>     for (std::size_t i = 1; i < parts.size(); ++i) {
>       out.outside = weaker(out.outside, parts[i].outside);
>       out.inside = bound_at_best(weaker(out.inside, parts[i].inside));
>       out.lipschitz = std::max(out.lipschitz, parts[i].lipschitz);
>       out.complete = out.complete && parts[i].complete;
>     }
>     return out;
>   }
>   static DistanceClass offset(const DistanceClass& c, double r) {
>     if (r == 0.0) {
>       return c;
>     }
>     // Growing moves the surface to where the outside value equals r, so the outside must be the
>     // true distance, or the surface is in the wrong place. Shrinking needs the same of the inside.
>     const DistanceKind moved = r > 0.0 ? c.outside : c.inside;
>     if (moved != DistanceKind::Exact || !c.complete) {
>       return no_promise();
>     }
>     if (r > 0.0) {
>       return {DistanceKind::Exact, bound_at_best(c.inside), c.lipschitz, true};
>     }
>     return {bound_at_best(c.outside), DistanceKind::Exact, c.lipschitz, true};
>   }
>
>   const Graph& g_;
>   std::map<std::uint64_t, DistanceClass> memo_;
> };
>
> }  // namespace
>
> std::string_view kind_name(Kind k) { return info(k).name; }
>
> NodeId Graph::add(Kind kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
>                   std::string_view name) {
>   Node n;
>   n.id = NodeId{next_node_++};
>   n.kind = kind;
>   n.name = std::string(name);
>   n.inputs.assign(inputs.begin(), inputs.end());
>   n.args.assign(args.begin(), args.end());
>   nodes_.push_back(std::move(n));
>   return nodes_.back().id;
> }
>
> NodeId Graph::add(Kind kind, std::initializer_list<NodeId> inputs,
>                   std::initializer_list<Scalar> args, std::string_view name) {
>   return add(kind, std::span<const NodeId>(inputs.begin(), inputs.size()),
>              std::span<const Scalar>(args.begin(), args.size()), name);
> }
>
> NodeId Graph::add_sweep(const ResourceId& swept, std::string_view name) {
>   const NodeId id = add(Kind::Sweep, {}, {}, name);
>   nodes_.back().resources.push_back(swept);
>   return id;
> }
>
> NodeId Graph::add_face_set(const ResourceId& solid, bool exact, std::string_view name) {
>   const NodeId id = add(Kind::FaceSet, {}, {Scalar(exact ? 1.0 : 0.0)}, name);
>   nodes_.back().resources.push_back(solid);
>   return id;
> }
>
> ParamId Graph::add_param(std::string_view name, double value) {
>   params_.push_back({ParamId{next_param_++}, std::string(name), value});
>   return params_.back().id;
> }
>
> bool Graph::restore(std::vector<Node> nodes, std::vector<Param> params, std::uint64_t next_node,
>                     std::uint64_t next_param, Graph& out) {
>   std::uint64_t last = 0;
>   for (const Node& n : nodes) {
>     if (n.id.v <= last) {
>       return false;
>     }
>     last = n.id.v;
>   }
>   if (next_node <= last) {
>     return false;
>   }
>   last = 0;
>   for (const Param& p : params) {
>     if (p.id.v <= last) {
>       return false;
>     }
>     last = p.id.v;
>   }
>   if (next_param <= last) {
>     return false;
>   }
>   Graph g;
>   g.nodes_ = std::move(nodes);
>   g.params_ = std::move(params);
>   g.next_node_ = next_node;
>   g.next_param_ = next_param;
>   out = std::move(g);
>   return true;
> }
>
> Graph Graph::with_param(ParamId id, double value) const {
>   Graph out = *this;
>   for (Param& p : out.params_) {
>     if (p.id == id) {
>       p.value = value;
>     }
>   }
>   return out;
> }
>
> Graph Graph::with_node(const Node& node) const {
>   Graph out = *this;
>   for (Node& n : out.nodes_) {
>     if (n.id == node.id) {
>       n = node;
>     }
>   }
>   return out;
> }
>
> Graph Graph::without_node(NodeId id) const {
>   Graph out = *this;
>   std::erase_if(out.nodes_, [&](const Node& n) { return n.id == id; });
>   for (Node& n : out.nodes_) {
>     std::erase(n.inputs, id);
>   }
>   return out;
> }
>
> const Node* Graph::find(NodeId id) const {
>   const auto it = std::lower_bound(nodes_.begin(), nodes_.end(), id,
>                                    [](const Node& n, NodeId want) { return n.id < want; });
>   return (it != nodes_.end() && it->id == id) ? &*it : nullptr;
> }
>
> const Param* Graph::find_param(ParamId id) const {
>   const auto it = std::lower_bound(params_.begin(), params_.end(), id,
>                                    [](const Param& p, ParamId want) { return p.id < want; });
>   return (it != params_.end() && it->id == id) ? &*it : nullptr;
> }
>
> double Graph::value(const Scalar& s) const {
>   if (const double* literal = std::get_if<double>(&s)) {
>     return *literal;
>   }
>   const Param* p = find_param(std::get<ParamId>(s));
>   return p != nullptr ? p->value : std::numeric_limits<double>::quiet_NaN();
> }
>
> std::vector<NodeId> Graph::active_inputs(const Node& node) const {
>   std::vector<NodeId> out;
>   for (const NodeId id : node.inputs) {
>     const Node* n = find(id);
>     if (n == nullptr || !n->suppressed) {
>       out.push_back(id);
>     }
>   }
>   return out;
> }
>
> DistanceClass Graph::classify(NodeId id) const { return Classifier(*this).of(id); }
>
> std::vector<Diagnostic> Graph::check_nodes() const {
>   std::vector<Diagnostic> out;
>   for (const Node& n : nodes_) {
>     for (Diagnostic& d : check_node(*this, n)) {
>       out.push_back(std::move(d));
>     }
>   }
>   return out;
> }
>
> std::vector<Diagnostic> Graph::validate(NodeId root) const {
>   std::vector<Diagnostic> out;
>   const Node* top = find(root);
>   if (top == nullptr) {
>     Diagnostic d;
>     d.severity = Severity::Error;
>     d.code = "graph.missing_node";
>     d.entity_id = root.v;
>     d.message = "node #" + std::to_string(root.v) + " does not exist";
>     d.effect = "There is no shape to build.";
>     out.push_back(std::move(d));
>     return out;
>   }
>   if (top->suppressed) {
>     out.push_back(
>         error(*top, "graph.suppressed", describe(*top) + " is suppressed",
>               "Nothing is left of the shape. Unsuppress it, or build from another node."));
>   }
>
>   // Depth first, each node once. 1: being visited (an input that leads back here is a cycle),
>   // 2: done.
>   Classifier classes(*this);
>   std::map<std::uint64_t, int> state;
>   struct Visit {
>     const Node* node;
>     std::size_t next = 0;
>   };
>   std::vector<Visit> stack{{top}};
>   state[root.v] = 1;
>   while (!stack.empty()) {
>     Visit& v = stack.back();
>     const Node& n = *v.node;
>     if (v.next == 0) {
>       std::vector<Diagnostic> own = check_node(*this, n);
>       out.insert(out.end(), own.begin(), own.end());
>     }
>     if (v.next < n.inputs.size()) {
>       const std::size_t i = v.next++;
>       const Node* child = find(n.inputs[i]);
>       if (child == nullptr) {
>         out.push_back(
>             error(n, "graph.missing_node",
>                   describe(n) + ": its input #" + std::to_string(n.inputs[i].v) + " does not exist",
>                   "The shape cannot be built."));
>         continue;
>       }
>       if (child->suppressed) {
>         // A Boolean does without a suppressed input, except the one a difference starts from.
>         const bool needed = !is_boolean(n.kind) || (n.kind == Kind::Difference && i == 0) ||
>                             active_inputs(n).empty();
>         if (needed) {
>           out.push_back(error(n, "graph.suppressed",
>                               describe(n) + ": its input " + describe(*child) + " is suppressed",
>                               "Nothing is left for this node to work on. Unsuppress the input, "
>                               "or suppress this node too."));
>         }
>         continue;
>       }
>       int& s = state[child->id.v];
>       if (s == 1) {
>         out.push_back(
>             error(n, "graph.cycle",
>                   describe(n) + ": its input " + describe(*child) + " leads back to itself",
>                   "The shape cannot be built."));
>       } else if (s == 0) {
>         s = 1;
>         stack.push_back({child});
>       }
>       continue;
>     }
>     // All inputs seen: the rules that need to know what the input promises.
>     if (n.kind == Kind::Offset && check_node(*this, n).empty()) {
>       const Node* child = find(n.inputs[0]);
>       const double r = value(n.args[0]);
>       if (child != nullptr && !child->suppressed && r != 0.0) {
>         const DistanceClass c = classes.of(child->id);
>         const DistanceKind moved = r > 0.0 ? c.outside : c.inside;
>         if (!c.complete) {
>           out.push_back(error(n, "graph.incomplete_input",
>                               describe(n) + ": part of the surface of its input " +
>                                   describe(*child) + " is known only by a bounding volume",
>                               "An offset needs the true shape. The import report lists the faces "
>                               "that could not be evaluated exactly."));
>         } else if (moved != DistanceKind::Exact) {
>           out.push_back(error(
>               n, "graph.offset_of_bound",
>               describe(n) + ": " + (r > 0.0 ? "outside" : "inside") + " its input " +
>                   describe(*child) + " the distance is " + to_string(moved) +
>                   ", not exact, so the offset surface would be in the wrong place",
>               "Offset the parts before combining them, or import the shape as one solid. A node "
>               "that recomputes the true distance (Redistance) is planned."));
>         }
>       }
>     }
>     state[n.id.v] = 2;
>     stack.pop_back();
>   }
>   return out;
> }
>
> }  // namespace fg::graph
> ```
<!-- context:end -->

## Connections
- [[Classifier]] - `contains` [EXTRACTED]
- [[Graphactive_inputs()]] - `contains` [EXTRACTED]
- [[Graphadd()]] - `contains` [EXTRACTED]
- [[Graphadd_face_set()]] - `contains` [EXTRACTED]
- [[Graphadd_param()]] - `contains` [EXTRACTED]
- [[Graphadd_sweep()]] - `contains` [EXTRACTED]
- [[Graphcheck_nodes()]] - `contains` [EXTRACTED]
- [[Graphclassify()]] - `contains` [EXTRACTED]
- [[Graphfind()]] - `contains` [EXTRACTED]
- [[Graphfind_param()]] - `contains` [EXTRACTED]
- [[Graphrestore()]] - `contains` [EXTRACTED]
- [[Graphvalidate()]] - `contains` [EXTRACTED]
- [[Graphvalue()]] - `contains` [EXTRACTED]
- [[Graphwith_node()]] - `contains` [EXTRACTED]
- [[Graphwith_param()]] - `contains` [EXTRACTED]
- [[Graphwithout_node()]] - `contains` [EXTRACTED]
- [[KindInfo]] - `contains` [EXTRACTED]
- [[Limits]] - `imports` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[check_node()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[describe()]] - `contains` [EXTRACTED]
- [[error()]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[info()]] - `contains` [EXTRACTED]
- [[is_boolean()]] - `contains` [EXTRACTED]
- [[kind_name()]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[no_promise()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149