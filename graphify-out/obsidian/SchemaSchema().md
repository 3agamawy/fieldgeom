---
source_file: "src/step/schema.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Schema::Schema()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`Schema::Schema` · in [[schema.cpp]] · [src/step/schema.cpp:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:74)

```cpp
Schema::Schema() {
  entities_.resize(kEntCount);
  for (std::size_t i = 0; i < kEntCount; ++i) {
    entities_[i].name = kEntities[i].name;
    by_name_.emplace(entities_[i].name, static_cast<Ent>(i));
  }
  for (std::size_t i = 0; i < kEntCount; ++i) {
    EntityInfo& e = entities_[i];
    for (std::string_view s : words(kEntities[i].supers)) {
      const auto it = by_name_.find(s);
      if (it == by_name_.end()) table_error("unknown supertype", s, e.name);
      e.supers.push_back(it->second);
    }
    for (std::string_view a : words(kEntities[i].attrs)) {
      if (a.ends_with('?')) a.remove_suffix(1);
      e.attrs.push_back(a);
    }
    // Only the geometry roles apply to a type of the table. The other patterns are for names
    // the table does not hold.
    for (const RawClass& c : kClasses) {
      if (c.role != Role::Ignored && matches(c.pattern, e.name)) {
        e.role = c.role;
        e.label = c.label;
        break;
      }
    }
  }
  // Layout: supertypes first, in the order they are declared, each one once, then the type.
  for (std::size_t i = 0; i < kEntCount; ++i) {
    std::vector<Ent> order;
    std::vector<std::pair<Ent, std::size_t>> stack{{static_cast<Ent>(i), 0}};
    while (!stack.empty()) {
      auto& [ent, next] = stack.back();
      const EntityInfo& info = entities_[static_cast<std::size_t>(ent)];
      if (next < info.supers.size()) {
        const Ent super = info.supers[next++];
        if (stack.size() > kEntCount) table_error("supertypes form a cycle at", info.name, "");
        stack.emplace_back(super, 0);
        continue;
      }
      bool seen = false;
      for (Ent o : order) seen = seen || o == ent;
      if (!seen) order.push_back(ent);
      stack.pop_back();
    }
    EntityInfo& e = entities_[i];
    std::uint16_t offset = 0;
    for (Ent o : order) {
      e.layout.emplace_back(o, offset);
      offset =
          static_cast<std::uint16_t>(offset + entities_[static_cast<std::size_t>(o)].attrs.size());
      const auto bit = static_cast<std::size_t>(o);
      e.ancestors[bit / 64] |= std::uint64_t{1} << (bit % 64);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[matches()]] - `calls` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[table_error()]] - `calls` [EXTRACTED]
- [[words()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan