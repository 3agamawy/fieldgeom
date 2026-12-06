---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Schema

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema` · in [[schema.h]] · [src/step/schema.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:59)

```cpp
class Schema {
 public:
  static const Schema& get();

  // Ent::None when the name is not an entity of the table.
  Ent find(std::string_view name) const;
  const EntityInfo& info(Ent e) const { return entities_[static_cast<std::size_t>(e)]; }
  bool is_a(Ent e, Ent ancestor) const {
    const auto a = static_cast<std::size_t>(ancestor);
    return (info(e).ancestors[a / 64] >> (a % 64)) & 1u;
  }
  // Where the own attributes of `owner` begin in a one-name instance of `type`. -1: `owner` is
  // not `type` or one of its supertypes.
  int offset(Ent type, Ent owner) const;
  // The attribute `name` declared by `owner`. Stops the program when there is none: that is a
  // mistake in the reader, not in a file.
  Attr attr(Ent owner, std::string_view name) const;
  std::string_view attr_name(Attr a) const { return info(a.owner).attrs[a.index]; }

  // The role of a type name, in the table or not, and its label when it has one.
  Role classify(std::string_view name, std::string_view* label = nullptr) const;

 private:
  Schema();
  std::vector<EntityInfo> entities_;
  std::unordered_map<std::string_view, Ent> by_name_;
};
```
<!-- context:end -->

## Connections
- [[dot-attr()]] - `method` [EXTRACTED]
- [[dot-attr_name()]] - `method` [EXTRACTED]
- [[dot-classify()_1]] - `method` [EXTRACTED]
- [[dot-find()_4]] - `method` [EXTRACTED]
- [[dot-get()_2]] - `method` [EXTRACTED]
- [[dot-info()_4]] - `method` [EXTRACTED]
- [[dot-is_a()]] - `method` [EXTRACTED]
- [[dot-offset()]] - `method` [EXTRACTED]
- [[Ent]] - `references` [EXTRACTED]
- [[EntityInfo]] - `references` [EXTRACTED]
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - `implements` [INFERRED]
- [[Reader]] - `references` [EXTRACTED]
- [[Schemaget()]] - `references` [EXTRACTED]
- [[by_name_]] - `defines` [EXTRACTED]
- [[entities_]] - `defines` [EXTRACTED]
- [[schema.h]] - `contains` [EXTRACTED]
- [[string_view_7]] - `references` [EXTRACTED]
- [[unordered_map_1]] - `references` [EXTRACTED]
- [[vector_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan