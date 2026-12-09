---
source_file: "src/step/schema.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# schema.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/schema.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h) · 87 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What the reader knows about STEP entity types: their names, their supertypes and the order of
// their attributes. The facts live in entity_table.inc, which tools/express_attrs.py checks
// against the public EXPRESS schemas. This file only makes that table usable.
//
// An attribute is addressed by the entity that declares it and its position among that entity's
// own attributes. Where the value stands in a file depends on how the instance is written:
//   #1=CIRCLE('',#2,5.);                      one type: inherited attributes first
//   #1=(LENGTH_UNIT()NAMED_UNIT(*)SI_UNIT(.MILLI.,.METRE.));   several: each with its own only
```

> [!abstract]- Full source (87 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // What the reader knows about STEP entity types: their names, their supertypes and the order of
> // their attributes. The facts live in entity_table.inc, which tools/express_attrs.py checks
> // against the public EXPRESS schemas. This file only makes that table usable.
> //
> // An attribute is addressed by the entity that declares it and its position among that entity's
> // own attributes. Where the value stands in a file depends on how the instance is written:
> //   #1=CIRCLE('',#2,5.);                      one type: inherited attributes first
> //   #1=(LENGTH_UNIT()NAMED_UNIT(*)SI_UNIT(.MILLI.,.METRE.));   several: each with its own only
> #pragma once
>
> #include <array>
> #include <cstdint>
> #include <string_view>
> #include <unordered_map>
> #include <utility>
> #include <vector>
>
> namespace fg::step {
>
> enum class Ent : std::uint16_t {
> #define FG_ENTITY(name, supers, attrs) name,
> #define FG_CLASS(pattern, role, label)
> #include "entity_table.inc"
> #undef FG_ENTITY
> #undef FG_CLASS
>   Count,
>   None = 0xFFFF
> };
> inline constexpr std::size_t kEntCount = static_cast<std::size_t>(Ent::Count);
>
> // What the reader does with a type.
> enum class Role : std::uint8_t {
>   Known,        // read
>   Deferred,     // geometry that may be read later. Its faces are bound-only
>   Unsupported,  // geometry that is not read
>   Ignored,      // not geometry: presentation, annotation, administration, property values
>   Unknown       // not in the table at all
> };
>
> struct Attr {
>   Ent owner = Ent::None;
>   std::uint16_t index = 0;
> };
>
> struct EntityInfo {
>   std::string_view name;
>   Role role = Role::Known;  // Known, Deferred or Unsupported
>   std::string_view label;   // for Deferred and Unsupported: what it is, in words
>   std::vector<Ent> supers;
>   std::vector<std::string_view> attrs;  // its own attributes
>   // Itself and every supertype, each with the position of its first own attribute in an instance
>   // that is written with one type name.
>   std::vector<std::pair<Ent, std::uint16_t>> layout;
>   std::array<std::uint64_t, (kEntCount + 63) / 64> ancestors{};  // bit set, itself included
> };
>
> class Schema {
>  public:
>   static const Schema& get();
>
>   // Ent::None when the name is not an entity of the table.
>   Ent find(std::string_view name) const;
>   const EntityInfo& info(Ent e) const { return entities_[static_cast<std::size_t>(e)]; }
>   bool is_a(Ent e, Ent ancestor) const {
>     const auto a = static_cast<std::size_t>(ancestor);
>     return (info(e).ancestors[a / 64] >> (a % 64)) & 1u;
>   }
>   // Where the own attributes of `owner` begin in a one-name instance of `type`. -1: `owner` is
>   // not `type` or one of its supertypes.
>   int offset(Ent type, Ent owner) const;
>   // The attribute `name` declared by `owner`. Stops the program when there is none: that is a
>   // mistake in the reader, not in a file.
>   Attr attr(Ent owner, std::string_view name) const;
>   std::string_view attr_name(Attr a) const { return info(a.owner).attrs[a.index]; }
>
>   // The role of a type name, in the table or not, and its label when it has one.
>   Role classify(std::string_view name, std::string_view* label = nullptr) const;
>
>  private:
>   Schema();
>   std::vector<EntityInfo> entities_;
>   std::unordered_map<std::string_view, Ent> by_name_;
> };
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[Array_13]] - `imports` [EXTRACTED]
- [[Attr]] - `contains` [EXTRACTED]
- [[Ent]] - `contains` [EXTRACTED]
- [[EntityInfo]] - `contains` [EXTRACTED]
- [[Role]] - `contains` [EXTRACTED]
- [[Schema]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[schema.cpp]] - `imports` [EXTRACTED]
- [[string_view_38]] - `imports` [EXTRACTED]
- [[unordered_map_5]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_123]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225