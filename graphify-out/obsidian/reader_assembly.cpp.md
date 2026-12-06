---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# reader_assembly.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/reader_assembly.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp) · 726 lines

Recent commits:

- 2026-12-03 · `936aa5bd` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `db82070d` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Products, representations and the assembly structure.
//
// A product definition has a shape through SHAPE_DEFINITION_REPRESENTATION. Representations that
// a relationship without a transformation joins describe the same shape, and so do several
// representations of one product definition: such a set is a group, and a group with solids
// becomes one part. One product is used in another through NEXT_ASSEMBLY_USAGE_OCCURRENCE. Where
// the component sits is said in one of two ways: by a relationship with a transformation between
// the two representations, or by a mapped item in the parent's representation.
```

> [!abstract]- Full source (726 lines)
> ```cpp
> // Products, representations and the assembly structure.
> //
> // A product definition has a shape through SHAPE_DEFINITION_REPRESENTATION. Representations that
> // a relationship without a transformation joins describe the same shape, and so do several
> // representations of one product definition: such a set is a group, and a group with solids
> // becomes one part. One product is used in another through NEXT_ASSEMBLY_USAGE_OCCURRENCE. Where
> // the component sits is said in one of two ways: by a relationship with a transformation between
> // the two representations, or by a mapped item in the parent's representation.
> #include <algorithm>
> #include <numeric>
>
> #include "reader_impl.h"
>
> namespace fg::step {
> namespace {
>
> constexpr std::string_view kAtOrigin = "the component is placed at the origin of its parent";
> constexpr std::string_view kNoUse = "this use of one product in another is left out";
> constexpr std::string_view kNoLink = "the shape is read without that link";
> constexpr std::uint32_t kRemoved = 0xFFFFFFFFu;
>
> std::uint64_t pair_key(std::uint32_t parent, std::uint32_t child) {
>   return (static_cast<std::uint64_t>(parent) << 32) | child;
> }
>
> }  // namespace
>
> void Reader::read_structure() {
>   const Inst n = static_cast<Inst>(file_.instances.size());
>
>   // 1. What there is.
>   std::vector<Inst> relationships, shape_links, context_links, usage_list, definitions, solids;
>   for (Inst i = 0; i < n; ++i) {
>     if (principal_[i] == Ent::None) continue;
>     if (is(i, Ent::REPRESENTATION)) {
>       if (is(i, Ent::DEFINITIONAL_REPRESENTATION)) continue;
>       // A saved view shows a part through a mapped item, as an assembly places one: the view
>       // places nothing, and its camera is no placement.
>       if (is_view(i)) continue;
>       rep_index_.emplace(i, static_cast<std::uint32_t>(reps_.size()));
>       RepInfo rep;
>       rep.inst = i;
>       reps_.push_back(std::move(rep));
>     } else if (is(i, Ent::REPRESENTATION_RELATIONSHIP)) {
>       relationships.push_back(i);
>     } else if (is(i, Ent::SHAPE_DEFINITION_REPRESENTATION)) {
>       shape_links.push_back(i);
>     } else if (is(i, Ent::CONTEXT_DEPENDENT_SHAPE_REPRESENTATION)) {
>       context_links.push_back(i);
>     } else if (is(i, Ent::NEXT_ASSEMBLY_USAGE_OCCURRENCE)) {
>       usage_list.push_back(i);
>     } else if (is(i, Ent::PRODUCT_DEFINITION)) {
>       definitions.push_back(i);
>     } else if (is(i, Ent::MANIFOLD_SOLID_BREP)) {
>       solids.push_back(i);
>     }
>   }
>
>   // 2. Which representations describe the same shape.
>   std::vector<std::uint32_t> parent(reps_.size());
>   std::iota(parent.begin(), parent.end(), 0u);
>   const auto find = [&](std::uint32_t a) {
>     while (parent[a] != a) {
>       parent[a] = parent[parent[a]];
>       a = parent[a];
>     }
>     return a;
>   };
>   const auto unite = [&](std::uint32_t a, std::uint32_t b) {
>     a = find(a);
>     b = find(b);
>     if (a != b) parent[std::max(a, b)] = std::min(a, b);
>   };
>   std::vector<Inst> placing_relationships;
>   for (Inst rr : relationships) {
>     if (is(rr, Ent::REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION)) {
>       placing_relationships.push_back(rr);
>       continue;
>     }
>     const Inst r1 = follow(rr, a_.rep_1, kNoLink);
>     const Inst r2 = r1 == kNoInst ? kNoInst : follow(rr, a_.rep_2, kNoLink);
>     if (r2 == kNoInst) continue;
>     const auto k1 = rep_index_.find(r1);
>     const auto k2 = rep_index_.find(r2);
>     if (k1 == rep_index_.end() || k2 == rep_index_.end()) continue;  // not between two shapes
>     unite(k1->second, k2->second);
>     use(rr);
>   }
>   std::unordered_map<Inst, std::uint32_t> rep_of_definition;
>   for (Inst link : shape_links) {
>     const Inst property = follow(link, a_.representation_definition, kNoLink);
>     const Inst rep = property == kNoInst ? kNoInst : follow(link, a_.used_representation, kNoLink);
>     if (rep == kNoInst) continue;
>     const auto k = rep_index_.find(rep);
>     if (k == rep_index_.end() || !is(property, Ent::PROPERTY_DEFINITION)) continue;
>     const Inst what = follow(property, a_.property_definition, kNoLink);
>     if (what == kNoInst) continue;
>     if (is(what, Ent::PRODUCT_DEFINITION)) {
>       const auto [it, fresh] = rep_of_definition.emplace(what, k->second);
>       if (!fresh) unite(it->second, k->second);
>     } else if (is(what, Ent::NEXT_ASSEMBLY_USAGE_OCCURRENCE)) {
>       if (reps_[k->second].usage == kNoInst) reps_[k->second].usage = what;
>     } else {
>       continue;  // the shape of something else, such as an aspect of a shape: not read
>     }
>     use(link);
>     use(property);
>   }
>   std::vector<std::uint32_t> group_of_root(reps_.size(), kNoGroup);
>   for (std::uint32_t k = 0; k < reps_.size(); ++k) {
>     const std::uint32_t root = find(k);
>     if (group_of_root[root] == kNoGroup) {
>       group_of_root[root] = static_cast<std::uint32_t>(groups_.size());
>       groups_.emplace_back();
>     }
>     reps_[k].group = group_of_root[root];
>     Group& group = groups_[reps_[k].group];
>     group.reps.push_back(k);
>     group.usage_only = group.usage_only && reps_[k].usage != kNoInst;
>   }
>   for (Inst pd : definitions) {
>     const auto it = rep_of_definition.find(pd);
>     if (it == rep_of_definition.end()) continue;
>     const std::uint32_t g = reps_[it->second].group;
>     groups_[g].products.push_back(pd);
>     groups_[g].usage_only = false;
>     group_of_product_.emplace(pd, g);
>   }
>
>   // 3. What each representation holds, and the solids.
>   for (RepInfo& rep : reps_) {
>     std::string_view what;
>     const Role r = role(rep.inst, &what);
>     if (r == Role::Unsupported || r == Role::Deferred) {
>       diag(Severity::Warning, "step.unsupported_content", rep.inst,
>            label(rep.inst) + " (" + std::string(what) + ") is not converted",
>            "what it holds is missing from the result");
>       reported(rep.inst);
>       continue;
>     }
>     scan_items(rep);
>   }
>   for (std::uint32_t g = 0; g < groups_.size(); ++g) {
>     bool has_solids = false;
>     for (std::uint32_t k : groups_[g].reps) has_solids = has_solids || !reps_[k].solids.empty();
>     if (has_solids) build_part(g);
>   }
>   const std::int32_t loose_part = loose_solids(solids);
>   if (cancelled_) return;
>
>   // 4. Products, and the uses of one product in another.
>   for (Inst pd : definitions) {
>     if (group_of_product_.count(pd) != 0) component_for_product(pd);
>   }
>   for (Inst usage : usage_list) resolve_usage(usage);
>   for (const RepInfo& rep : reps_) {
>     for (Inst item : rep.mapped) {
>       if (rep.usage != kNoInst) usage_of_mapped_.emplace(item, rep.usage);
>       const auto known = mapped_index_.find(item);
>       if (known == mapped_index_.end()) {
>         resolve_mapped(item, rep);
>       } else if (rep.usage == kNoInst && groups_[mapped_[known->second].parent_group].usage_only) {
>         // Listed by a usage's own representation and by the parent's: the parent's counts.
>         mapped_[known->second].rep = rep.inst;
>         mapped_[known->second].parent_group = rep.group;
>       }
>     }
>   }
>   struct Waiting {
>     std::vector<std::uint32_t> items;  // indices into mapped_
>     std::size_t next = 0;
>   };
>   std::unordered_map<std::uint64_t, Waiting> by_pair;
>   for (std::uint32_t k = 0; k < mapped_.size(); ++k) {
>     const Mapped& m = mapped_[k];
>     if (!m.done) by_pair[pair_key(m.parent_group, m.child_group)].items.push_back(k);
>   }
>   const auto usage_name = [&](Inst usage) { return std::string(text(get(usage, a_.usage_name))); };
>
>   // 4a. Placements by a relationship between the two representations.
>   for (Inst link : context_links) {
>     const Inst rr = follow(link, a_.representation_relation, kAtOrigin);
>     const Inst property =
>         rr == kNoInst ? kNoInst : follow(link, a_.represented_product_relation, kAtOrigin);
>     const Inst usage =
>         property == kNoInst ? kNoInst : follow(property, a_.property_definition, kAtOrigin);
>     if (usage == kNoInst) continue;
>     const auto found = usages_.find(usage);
>     if (found == usages_.end()) {
>       diag(Severity::Warning, "step.unsupported_placement", link,
>            label(link) + " places " + label(usage) +
>                ", which is not a use of one product in another that this reader knows",
>            "that placement is not applied");
>       reported(link);
>       reported(rr);
>       continue;
>     }
>     use(link);
>     use(property);
>     Usage& u = found->second;
>     if (!u.valid || u.placed) {
>       use(rr);  // the usage said why, or it is a second statement of a placement already read
>       continue;
>     }
>     Transform t;
>     std::uint32_t child_rep_group = kNoGroup;
>     if (placement_from_relationship(rr, component_group_[u.child], component_group_[u.parent], t,
>                                     child_rep_group)) {
>       if (child_rep_group != kNoGroup) adopt(u.child, child_rep_group);
>     } else {
>       t = Transform{};
>       if (state_[rr] == State::Unseen) reported(rr);
>     }
>     add_occurrence(u.parent, u.child, t, usage_name(usage), usage);
>     u.placed = true;
>   }
>   for (Inst rr : placing_relationships) {
>     if (state_[rr] != State::Unseen) continue;
>     diag(Severity::Warning, "step.unsupported_placement", rr,
>          label(rr) + " places one shape in another, and no use of a product refers to it",
>          "that placement is not applied");
>     reported(rr);
>   }
>
>   // 4b. Placements by a mapped item that a usage's own representation holds.
>   for (Mapped& m : mapped_) {
>     const auto link = usage_of_mapped_.find(m.item);
>     if (link == usage_of_mapped_.end() || m.done) continue;
>     m.done = true;
>     Usage& u = usages_.find(link->second)->second;
>     if (!u.valid || u.placed) continue;
>     Transform t;
>     if (!placement_from_mapped_item(m, t)) t = Transform{};
>     adopt(u.child, m.child_group);
>     std::string name = usage_name(link->second);
>     if (name.empty()) name = std::string(text(get(m.item, a_.item_name)));
>     add_occurrence(u.parent, u.child, t, std::move(name), link->second);
>     u.placed = true;
>   }
>
>   // 4c. Usages that nothing has placed yet: a mapped item in the parent's shape that places the
>   // child's shape is taken to be theirs. Failing that, the component sits at the origin.
>   for (Inst usage : usage_list) {
>     Usage& u = usages_.find(usage)->second;
>     if (!u.valid || u.placed) continue;
>     Transform t;
>     std::string name = usage_name(usage);
>     Mapped* mine = nullptr;
>     const std::uint32_t pg = component_group_[u.parent];
>     const std::uint32_t cg = component_group_[u.child];
>     if (pg != kNoGroup && cg != kNoGroup) {
>       if (const auto waiting = by_pair.find(pair_key(pg, cg)); waiting != by_pair.end()) {
>         Waiting& w = waiting->second;
>         while (w.next < w.items.size() && mapped_[w.items[w.next]].done) ++w.next;
>         if (w.next < w.items.size()) mine = &mapped_[w.items[w.next++]];
>       }
>     }
>     if (mine != nullptr) {
>       mine->done = true;
>       if (!placement_from_mapped_item(*mine, t)) t = Transform{};
>       if (name.empty()) name = std::string(text(get(mine->item, a_.item_name)));
>     } else {
>       diag(Severity::Warning, "step.occurrence_without_placement", usage,
>            label(usage) + " uses one product in another, and the file gives no placement for it",
>            std::string(kAtOrigin));
>     }
>     add_occurrence(u.parent, u.child, t, std::move(name), usage);
>     u.placed = true;
>   }
>
>   // 4d. Mapped items without a usage: shapes placed in shapes, with no product structure.
>   for (Mapped& m : mapped_) {
>     if (m.done) continue;
>     m.done = true;
>     if (groups_[m.parent_group].usage_only) continue;
>     Transform t;
>     if (!placement_from_mapped_item(m, t)) t = Transform{};
>     const std::uint32_t parent_component = component_for_group(m.parent_group);
>     const std::uint32_t child_component = component_for_group(m.child_group);
>     add_occurrence(parent_component, child_component, t,
>                    std::string(text(get(m.item, a_.item_name))), m.item);
>   }
>
>   // 5. Shapes with solids that belong to no product and that nothing places.
>   for (std::uint32_t g = 0; g < groups_.size(); ++g) {
>     const Group& group = groups_[g];
>     if (group.component < 0 && group.products.empty() && group.part >= 0) component_for_group(g);
>   }
>   auto& components = out_.assembly.components;
>   if (loose_part >= 0) {
>     io::Component c;
>     c.part = loose_part;
>     components.push_back(std::move(c));
>     component_group_.push_back(kNoGroup);
>   }
>   for (const Group& group : groups_) {
>     if (group.part >= 0 && group.component >= 0) {
>       out_.parts[static_cast<std::size_t>(group.part)].name =
>           components[static_cast<std::size_t>(group.component)].name;
>     }
>   }
>
>   // 6. The roots.
>   remove_cycles();
>   std::vector<std::uint8_t> used(components.size(), 0);
>   for (const io::Component& c : components) {
>     for (const io::Occurrence& o : c.children) used[o.component] = 1;
>   }
>   for (std::uint32_t c = 0; c < components.size(); ++c) {
>     if (used[c]) continue;
>     out_.assembly.roots.push_back(c);
>     const std::uint32_t g = component_group_[c];
>     if (g != kNoGroup && groups_[g].products.empty()) {
>       const Inst rep = reps_[groups_[g].reps[0]].inst;
>       diag(Severity::Info, "step.no_product_structure", rep,
>            label(rep) + " is a shape that belongs to no product",
>            "it is read as a part without a name");
>     }
>   }
> }
>
> // Sorts the items of a representation: solids, mapped items, and what is not converted.
> void Reader::scan_items(RepInfo& rep) {
>   const bool shape = is(rep.inst, Ent::SHAPE_REPRESENTATION);
>   const std::string in = " is an item of " + label(rep.inst);
>   for (const Value& v : list(get(rep.inst, a_.rep_items))) {
>     const Inst item = follow_item(rep.inst, a_.rep_items, v, "that item is missing from the shape");
>     if (item == kNoInst) continue;
>     if (is(item, Ent::MAPPED_ITEM)) {
>       rep.mapped.push_back(item);
>       continue;
>     }
>     std::string_view what;
>     const Role r = role(item, &what);
>     if (r == Role::Known && is(item, Ent::MANIFOLD_SOLID_BREP)) {
>       rep.solids.push_back(item);
>       continue;
>     }
>     if (!shape) continue;
>     if (r == Role::Deferred || r == Role::Unsupported) {
>       diag(Severity::Warning, "step.unsupported_content", item,
>            label(item) + " (" + std::string(what) + ")" + in, "it is not converted");
>       reported(item);
>     } else if (r == Role::Unknown) {
>       diag(Severity::Warning, "step.unknown_type", item,
>            label(item) + ", of a type this reader does not know," + in, "it is not read");
>       reported(item);
>     } else if (r == Role::Known && is(item, Ent::TOPOLOGICAL_REPRESENTATION_ITEM)) {
>       diag(Severity::Warning, "step.unsupported_content", item,
>            label(item) + in + " without being part of a solid", "it is not converted");
>       reported(item);
>     }
>     // Points, curves, surfaces and placements on their own are not shape: they are left alone.
>   }
> }
>
> void Reader::build_part(std::uint32_t g) {
>   Group& group = groups_[g];
>   io::Part part;
>   part_ = &part;
>   const Context* first = nullptr;
>   for (std::uint32_t k : group.reps) {
>     const RepInfo& rep = reps_[k];
>     if (rep.solids.empty()) continue;
>     const Context& c = context_of(rep.inst);
>     ctx_ = &c;
>     ++stamp_;
>     if (first == nullptr) {
>       first = &c;
>       part.units = c.units;
>       part.stated_tolerance = c.stated;
>       part.source = src(rep.inst);
>     } else if (c.units.length_to_mm != first->units.length_to_mm ||
>                c.units.angle_to_rad != first->units.angle_to_rad) {
>       diag(Severity::Warning, "step.mixed_units", rep.inst,
>            label(rep.inst) + " states other units than the first representation of the same shape",
>            "each solid is converted with the units of the representation that holds it. The "
>            "part reports the units of the first");
>     }
>     for (Inst s : rep.solids) {
>       if (cancelled_ || limit_reported_) {
>         reported(s);
>         continue;
>       }
>       if (!solids_read_.insert(s).second) {
>         diag(Severity::Warning, "step.shared_solid", s,
>              label(s) + " is an item of more than one representation",
>              "it is read once, with the units of the first representation that holds it");
>         continue;
>       }
>       solid(s);
>     }
>     use(rep.inst);
>   }
>   part_ = nullptr;
>   ctx_ = nullptr;
>   if (part.model.solids.empty()) return;
>   group.part = static_cast<std::int32_t>(out_.parts.size());
>   out_.parts.push_back(std::move(part));
> }
>
> // Solids that no representation lists. Returns the index of the part made for them, or -1.
> std::int32_t Reader::loose_solids(const std::vector<Inst>& solids) {
>   io::Part part;
>   part_ = &part;
>   ctx_ = &no_context_;
>   ++stamp_;
>   for (Inst s : solids) {
>     if (state_[s] != State::Unseen || role(s) != Role::Known) continue;
>     if (cancelled_ || limit_reported_) {
>       reported(s);
>       continue;
>     }
>     diag(Severity::Warning, "step.solid_without_representation", s,
>          label(s) + " is not an item of any representation of a shape that this reader reads",
>          "it is read as a part of its own, in millimetres: no units are tied to it");
>     solid(s);
>   }
>   part_ = nullptr;
>   ctx_ = nullptr;
>   if (part.model.solids.empty()) return -1;
>   out_.parts.push_back(std::move(part));
>   return static_cast<std::int32_t>(out_.parts.size() - 1);
> }
>
> std::string Reader::product_name(Inst pd) {
>   constexpr std::string_view effect = "the product is read without its name";
>   const Inst formation = follow(pd, a_.formation, effect);
>   const Inst product = formation == kNoInst ? kNoInst : follow(formation, a_.of_product, effect);
>   if (product == kNoInst) return {};
>   use(formation);
>   use(product);
>   std::string name(text(get(product, a_.product_name)));
>   if (name.empty()) name = std::string(text(get(product, a_.product_id)));
>   return name;
> }
>
> std::uint32_t Reader::component_for_product(Inst pd) {
>   if (const auto it = component_of_product_.find(pd); it != component_of_product_.end()) {
>     return it->second;
>   }
>   const auto index = static_cast<std::uint32_t>(out_.assembly.components.size());
>   io::Component c;
>   c.name = product_name(pd);
>   c.source = src(pd);
>   std::uint32_t g = kNoGroup;
>   if (const auto found = group_of_product_.find(pd); found != group_of_product_.end()) {
>     g = found->second;
>     Group& group = groups_[g];
>     c.part = group.part;
>     if (group.component < 0) group.component = static_cast<std::int32_t>(index);
>     for (std::uint32_t k : group.reps) use(reps_[k].inst);
>   }
>   out_.assembly.components.push_back(std::move(c));
>   component_group_.push_back(g);
>   component_of_product_.emplace(pd, index);
>   use(pd);
>   return index;
> }
>
> // The component that stands for a shape: its first product's, or one made for the shape alone.
> std::uint32_t Reader::component_for_group(std::uint32_t g) {
>   Group& group = groups_[g];
>   if (group.component >= 0) return static_cast<std::uint32_t>(group.component);
>   if (!group.products.empty()) return component_for_product(group.products[0]);
>   const auto index = static_cast<std::uint32_t>(out_.assembly.components.size());
>   io::Component c;
>   c.part = group.part;
>   c.source = src(reps_[group.reps[0]].inst);
>   out_.assembly.components.push_back(std::move(c));
>   component_group_.push_back(g);
>   group.component = static_cast<std::int32_t>(index);
>   for (std::uint32_t k : group.reps) use(reps_[k].inst);
>   return index;
> }
>
> // A product without a shape of its own takes the shape that its placement puts in its place.
> void Reader::adopt(std::uint32_t component, std::uint32_t g) {
>   if (g == kNoGroup || component_group_[component] != kNoGroup) return;
>   Group& group = groups_[g];
>   if (group.component >= 0 || !group.products.empty()) return;
>   component_group_[component] = g;
>   group.component = static_cast<std::int32_t>(component);
>   out_.assembly.components[component].part = group.part;
>   for (std::uint32_t k : group.reps) use(reps_[k].inst);
> }
>
> void Reader::resolve_usage(Inst usage) {
>   Usage u;
>   const Inst relating = follow(usage, a_.relating, kNoUse);
>   const Inst related = relating == kNoInst ? kNoInst : follow(usage, a_.related, kNoUse);
>   if (related != kNoInst) {
>     const Inst bad = !is(relating, Ent::PRODUCT_DEFINITION)  ? relating
>                      : !is(related, Ent::PRODUCT_DEFINITION) ? related
>                                                              : kNoInst;
>     if (bad != kNoInst) {
>       diag(Severity::Error, "step.unexpected_type", bad,
>            label(bad) + " stands where the definition of a product is needed", std::string(kNoUse));
>       reported(bad);
>       unusable(usage, bad == relating ? a_.relating : a_.related, bad, kNoUse);
>     } else {
>       u.parent = component_for_product(relating);
>       u.child = component_for_product(related);
>       u.valid = true;
>       use(usage);
>     }
>   }
>   usages_.emplace(usage, u);
> }
>
> void Reader::resolve_mapped(Inst item, const RepInfo& rep) {
>   constexpr std::string_view effect = "what this item places is left out";
>   Mapped m;
>   m.item = item;
>   m.rep = rep.inst;
>   m.parent_group = rep.group;
>   m.map = follow(item, a_.mapping_source, effect);
>   if (m.map != kNoInst) {
>     m.mapped_rep = follow(m.map, a_.mapped_representation, effect);
>     m.origin = m.mapped_rep == kNoInst ? kNoInst : follow(m.map, a_.mapping_origin, effect);
>     if (m.origin != kNoInst) {
>       if (const auto k = rep_index_.find(m.mapped_rep); k != rep_index_.end()) {
>         m.child_group = reps_[k->second].group;
>       } else {
>         not_a_representation(m.mapped_rep, effect);
>       }
>     }
>     if (m.child_group == kNoGroup) unusable(item, a_.mapping_source, m.map, effect);
>   }
>   m.done = m.child_group == kNoGroup;
>   mapped_index_.emplace(item, static_cast<std::uint32_t>(mapped_.size()));
>   mapped_.push_back(m);
> }
>
> void Reader::not_a_representation(Inst i, std::string_view effect) {
>   if (role(i) == Role::Unknown) {
>     diag(Severity::Warning, "step.unknown_type", i,
>          label(i) + ", of a type this reader does not know, stands where a shape is needed",
>          std::string(effect));
>   } else {
>     diag(Severity::Error, "step.unexpected_type", i,
>          label(i) + " stands where the representation of a shape is needed", std::string(effect));
>   }
>   reported(i);
> }
>
> // The frame of an item that places a component.
> Reader::Placement Reader::placement_frame(Inst item, const Context& c, Frame3& out) {
>   if (is(item, Ent::FUNCTIONALLY_DEFINED_TRANSFORMATION)) {
>     diag(Severity::Warning, "step.unsupported_placement", item,
>          label(item) + " places a component by a transformation operator, which is not read",
>          std::string(kAtOrigin));
>     reported(item);
>     return Placement::Unsupported;
>   }
>   return frame(item, c, out) ? Placement::Ok : Placement::Failed;
> }
>
> // The placement that a relationship between two representations states for a component.
> // `child_group` and `parent_group` are the shapes of the two products, where they have one.
> bool Reader::placement_from_relationship(Inst rr, std::uint32_t child_group,
>                                          std::uint32_t parent_group, Transform& t,
>                                          std::uint32_t& child_rep_group) {
>   const Inst r1 = follow(rr, a_.rep_1, kAtOrigin);
>   const Inst r2 = r1 == kNoInst ? kNoInst : follow(rr, a_.rep_2, kAtOrigin);
>   const Inst op = r2 == kNoInst ? kNoInst : follow(rr, a_.transformation_operator, kAtOrigin);
>   if (op == kNoInst) return false;
>   if (!is(op, Ent::ITEM_DEFINED_TRANSFORMATION)) {
>     diag(Severity::Warning, "step.unsupported_placement", op,
>          label(op) + " places a component in a way that is not read", std::string(kAtOrigin));
>     reported(op);
>     return false;
>   }
>   const Inst i1 = follow(op, a_.transform_item_1, kAtOrigin);
>   const Inst i2 = i1 == kNoInst ? kNoInst : follow(op, a_.transform_item_2, kAtOrigin);
>   if (i2 == kNoInst) return false;
>   const auto k1 = rep_index_.find(r1);
>   const auto k2 = rep_index_.find(r2);
>   if (k1 == rep_index_.end() || k2 == rep_index_.end()) {
>     not_a_representation(k1 == rep_index_.end() ? r1 : r2, kAtOrigin);
>     return false;
>   }
>   // Which of the two representations is the component's? The product structure decides. Where
>   // it cannot, the usual order does: the first is the component's.
>   const std::uint32_t g1 = reps_[k1->second].group;
>   const std::uint32_t g2 = reps_[k2->second].group;
>   bool child_first = true;
>   if (g1 != g2 && g1 != child_group && g2 != parent_group) {
>     child_first = !(g2 == child_group || g1 == parent_group);
>   }
>   const Inst child_rep = child_first ? r1 : r2;
>   const Inst parent_rep = child_first ? r2 : r1;
>   // Which item lies in which representation? As a rule each lies in the representation that
>   // stands at the same position.
>   Inst child_item = child_first ? i1 : i2;
>   Inst parent_item = child_first ? i2 : i1;
>   const bool in_place =
>       rep_has_item(child_rep, child_item) && rep_has_item(parent_rep, parent_item);
>   const bool crossed = rep_has_item(child_rep, parent_item) && rep_has_item(parent_rep, child_item);
>   if (crossed && !in_place) std::swap(child_item, parent_item);
>   if (!child_first || child_item != i1) {
>     diag(Severity::Warning, "step.placement_order", rr,
>          label(rr) +
>              " names the assembly's representation or placement first and the "
>              "component's second, against the usual order",
>          "which is which was decided from the products and from where each placement is listed");
>   }
>   Frame3 child_frame;
>   Frame3 parent_frame;
>   const Placement pc = placement_frame(child_item, context_of(child_rep), child_frame);
>   const Placement pp = pc == Placement::Ok
>                            ? placement_frame(parent_item, context_of(parent_rep), parent_frame)
>                            : Placement::Ok;
>   if (pc != Placement::Ok || pp != Placement::Ok) {
>     if (pc == Placement::Failed || pp == Placement::Failed) {
>       const bool first = (pc != Placement::Ok ? child_item : parent_item) == i1;
>       unusable(op, first ? a_.transform_item_1 : a_.transform_item_2, first ? i1 : i2, kAtOrigin);
>     }
>     return false;
>   }
>   t = compose(parent_frame, inverse(child_frame));
>   child_rep_group = child_first ? g1 : g2;
>   use(rr);
>   use(op);
>   return true;
> }
>
> bool Reader::placement_from_mapped_item(const Mapped& m, Transform& t) {
>   const Inst target_item = follow(m.item, a_.mapping_target, kAtOrigin);
>   if (target_item == kNoInst) return false;
>   Frame3 origin;
>   Frame3 target_frame;
>   const Placement po = placement_frame(m.origin, context_of(m.mapped_rep), origin);
>   if (po != Placement::Ok) {
>     if (po == Placement::Failed) unusable(m.item, a_.mapping_source, m.map, kAtOrigin);
>     return false;
>   }
>   const Placement pt = placement_frame(target_item, context_of(m.rep), target_frame);
>   if (pt != Placement::Ok) {
>     if (pt == Placement::Failed) unusable(m.item, a_.mapping_target, target_item, kAtOrigin);
>     return false;
>   }
>   t = compose(target_frame, inverse(origin));
>   use(m.item);
>   use(m.map);
>   return true;
> }
>
> bool Reader::rep_has_item(Inst rep, Inst item) {
>   const auto [it, fresh] = rep_items_.try_emplace(rep);
>   if (fresh) {
>     for (const Value& v : list(get(rep, a_.rep_items))) {
>       const Inst t = target(&v);
>       if (t != kNoInst) it->second.insert(t);
>     }
>   }
>   return it->second.count(item) != 0;
> }
>
> void Reader::add_occurrence(std::uint32_t parent, std::uint32_t child, const Transform& t,
>                             std::string name, Inst source) {
>   auto& components = out_.assembly.components;
>   io::Occurrence o;
>   o.component = child;
>   o.to_parent = t;
>   o.name = name.empty() ? components[child].name : std::move(name);
>   o.source = src(source);
>   components[parent].children.push_back(std::move(o));
> }
>
> // A component must not contain itself. The uses that would close a circle are reported and
> // left out.
> void Reader::remove_cycles() {
>   auto& components = out_.assembly.components;
>   enum : std::uint8_t { kWhite, kGrey, kBlack };
>   std::vector<std::uint8_t> colour(components.size(), kWhite);
>   struct Level {
>     std::uint32_t component;
>     std::size_t next;
>   };
>   std::vector<Level> stack;
>   bool removed = false;
>   for (std::uint32_t root = 0; root < components.size(); ++root) {
>     if (colour[root] != kWhite) continue;
>     colour[root] = kGrey;
>     stack.push_back({root, 0});
>     while (!stack.empty()) {
>       Level& top = stack.back();
>       auto& children = components[top.component].children;
>       if (top.next >= children.size()) {
>         colour[top.component] = kBlack;
>         stack.pop_back();
>         continue;
>       }
>       io::Occurrence& o = children[top.next++];
>       const std::uint32_t child = o.component;
>       if (colour[child] == kGrey) {
>         const std::string message =
>             "\"" + o.name + "\" puts " +
>             (components[child].name.empty() ? std::string("a component")
>                                             : "\"" + components[child].name + "\"") +
>             " inside itself, directly or through other components";
>         const std::int64_t at = file_.find(o.source.entity_id);
>         if (at >= 0) {
>           diag(Severity::Error, "step.assembly_cycle", static_cast<Inst>(at), message,
>                "this use is left out");
>           reported(static_cast<Inst>(at));
>         } else {
>           diags_.add(Severity::Error, "step.assembly_cycle", o.source, 0, message,
>                      "this use is left out");
>         }
>         o.component = kRemoved;
>         removed = true;
>       } else if (colour[child] == kWhite) {
>         colour[child] = kGrey;
>         stack.push_back({child, 0});
>       }
>     }
>   }
>   if (!removed) return;
>   for (io::Component& c : components) {
>     std::erase_if(c.children, [](const io::Occurrence& o) { return o.component == kRemoved; });
>   }
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[P1.8 assemblies]] - `implements` [INFERRED]
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - `rationale_for` [INFERRED]
- [[R2 a part is one group of representations that describe the same shape]] - `rationale_for` [INFERRED]
- [[Readeradd_occurrence()]] - `contains` [EXTRACTED]
- [[Readeradopt()]] - `contains` [EXTRACTED]
- [[Readerbuild_part()]] - `contains` [EXTRACTED]
- [[Readercomponent_for_group()]] - `contains` [EXTRACTED]
- [[Readercomponent_for_product()]] - `contains` [EXTRACTED]
- [[Readerloose_solids()]] - `contains` [EXTRACTED]
- [[Readernot_a_representation()]] - `contains` [EXTRACTED]
- [[Readerplacement_frame()]] - `contains` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `contains` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `contains` [EXTRACTED]
- [[Readerproduct_name()]] - `contains` [EXTRACTED]
- [[Readerremove_cycles()]] - `contains` [EXTRACTED]
- [[Readerrep_has_item()]] - `contains` [EXTRACTED]
- [[Readerresolve_mapped()]] - `contains` [EXTRACTED]
- [[Readerresolve_usage()]] - `contains` [EXTRACTED]
- [[Readerscan_items()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[pair_key()]] - `contains` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity