---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 8"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_8
---

# .read_structure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::read_structure` · in [[reader_impl.h]] · [src/step/reader_impl.h:189](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:189)

```cpp
  // --- products, representations, assemblies (reader_assembly.cpp) -----------------------------
  void read_structure();
```

Defined at [src/step/reader_assembly.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:28):

```cpp
void Reader::read_structure() {
  const Inst n = static_cast<Inst>(file_.instances.size());

  // 1. What there is.
  std::vector<Inst> relationships, shape_links, context_links, usage_list, definitions, solids;
  for (Inst i = 0; i < n; ++i) {
    if (principal_[i] == Ent::None) continue;
    if (is(i, Ent::REPRESENTATION)) {
      if (is(i, Ent::DEFINITIONAL_REPRESENTATION)) continue;
      // A saved view shows a part through a mapped item, as an assembly places one: the view
      // places nothing, and its camera is no placement.
      if (is_view(i)) continue;
      rep_index_.emplace(i, static_cast<std::uint32_t>(reps_.size()));
      RepInfo rep;
      rep.inst = i;
      reps_.push_back(std::move(rep));
    } else if (is(i, Ent::REPRESENTATION_RELATIONSHIP)) {
      relationships.push_back(i);
    } else if (is(i, Ent::SHAPE_DEFINITION_REPRESENTATION)) {
      shape_links.push_back(i);
    } else if (is(i, Ent::CONTEXT_DEPENDENT_SHAPE_REPRESENTATION)) {
      context_links.push_back(i);
    } else if (is(i, Ent::NEXT_ASSEMBLY_USAGE_OCCURRENCE)) {
      usage_list.push_back(i);
    } else if (is(i, Ent::PRODUCT_DEFINITION)) {
      definitions.push_back(i);
    } else if (is(i, Ent::MANIFOLD_SOLID_BREP)) {
      solids.push_back(i);
    }
  }

  // 2. Which representations describe the same shape.
  std::vector<std::uint32_t> parent(reps_.size());
  std::iota(parent.begin(), parent.end(), 0u);
  const auto find = [&](std::uint32_t a) {
    while (parent[a] != a) {
      parent[a] = parent[parent[a]];
      a = parent[a];
    }
    return a;
  };
  const auto unite = [&](std::uint32_t a, std::uint32_t b) {
    a = find(a);
    b = find(b);
    if (a != b) parent[std::max(a, b)] = std::min(a, b);
  };
  std::vector<Inst> placing_relationships;
  for (Inst rr : relationships) {
    if (is(rr, Ent::REPRESENTATION_RELATIONSHIP_WITH_TRANSFORMATION)) {
      placing_relationships.push_back(rr);
      continue;
    }
    const Inst r1 = follow(rr, a_.rep_1, kNoLink);
    const Inst r2 = r1 == kNoInst ? kNoInst : follow(rr, a_.rep_2, kNoLink);
    if (r2 == kNoInst) continue;
    const auto k1 = rep_index_.find(r1);
    const auto k2 = rep_index_.find(r2);
    if (k1 == rep_index_.end() || k2 == rep_index_.end()) continue;  // not between two shapes
    unite(k1->second, k2->second);
    use(rr);
  }
  std::unordered_map<Inst, std::uint32_t> rep_of_definition;
  for (Inst link : shape_links) {
    const Inst property = follow(link, a_.representation_definition, kNoLink);
    const Inst rep = property == kNoInst ? kNoInst : follow(link, a_.used_representation, kNoLink);
    if (rep == kNoInst) continue;
    const auto k = rep_index_.find(rep);
    if (k == rep_index_.end() || !is(property, Ent::PROPERTY_DEFINITION)) continue;
    const Inst what = follow(property, a_.property_definition, kNoLink);
    if (what == kNoInst) continue;
    if (is(what, Ent::PRODUCT_DEFINITION)) {
      const auto [it, fresh] = rep_of_definition.emplace(what, k->second);
      if (!fresh) unite(it->second, k->second);
    } else if (is(what, Ent::NEXT_ASSEMBLY_USAGE_OCCURRENCE)) {
      if (reps_[k->second].usage == kNoInst) reps_[k->second].usage = what;
    } else {
      continue;  // the shape of something else, such as an aspect of a shape: not read
    }
    use(link);
    use(property);
```
<!-- context:end -->

## Connections
- [[dot-add_occurrence()]] - `calls` [EXTRACTED]
- [[dot-adopt()]] - `calls` [EXTRACTED]
- [[dot-build_part()]] - `calls` [EXTRACTED]
- [[dot-component_for_group()]] - `calls` [EXTRACTED]
- [[dot-component_for_product()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-is_view()]] - `calls` [EXTRACTED]
- [[dot-label()_1]] - `calls` [EXTRACTED]
- [[dot-loose_solids()]] - `calls` [EXTRACTED]
- [[dot-placement_from_mapped_item()]] - `calls` [EXTRACTED]
- [[dot-placement_from_relationship()]] - `calls` [EXTRACTED]
- [[dot-remove_cycles()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-resolve_mapped()]] - `calls` [EXTRACTED]
- [[dot-resolve_usage()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[dot-scan_items()]] - `calls` [EXTRACTED]
- [[dot-text()_1]] - `calls` [EXTRACTED]
- [[dot-use()_7]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[pair_key()]] - `calls` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_8