---
source_file: "src/step/schema.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# schema.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/schema.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp) · 166 lines

Recent commits:

- 2026-12-03 · `db82070d` · P1 (in progress): STEP reader, B-rep checks and importer interface

> [!abstract]- Full source (166 lines)
> ```cpp
> #include "schema.h"
>
> #include <cstdio>
> #include <cstdlib>
>
> namespace fg::step {
> namespace {
>
> struct RawEntity {
>   const char* name;
>   const char* supers;
>   const char* attrs;
> };
> const RawEntity kEntities[] = {
> #define FG_ENTITY(name, supers, attrs) {#name, supers, attrs},
> #define FG_CLASS(pattern, role, label)
> #include "entity_table.inc"
> #undef FG_ENTITY
> #undef FG_CLASS
> };
>
> struct RawClass {
>   std::string_view pattern;
>   Role role;
>   std::string_view label;
> };
> const RawClass kClasses[] = {
> #define FG_ENTITY(name, supers, attrs)
> #define FG_CLASS(pattern, role, label) {pattern, Role::role, label},
> #include "entity_table.inc"
> #undef FG_ENTITY
> #undef FG_CLASS
> };
>
> std::vector<std::string_view> words(std::string_view text) {
>   std::vector<std::string_view> out;
>   std::size_t i = 0;
>   while (i < text.size()) {
>     while (i < text.size() && text[i] == ' ') ++i;
>     std::size_t j = i;
>     while (j < text.size() && text[j] != ' ') ++j;
>     if (j > i) out.push_back(text.substr(i, j - i));
>     i = j;
>   }
>   return out;
> }
>
> // A pattern is a name that may begin or end with '*'.
> bool matches(std::string_view pattern, std::string_view name) {
>   const bool open_front = !pattern.empty() && pattern.front() == '*';
>   if (open_front) pattern.remove_prefix(1);
>   const bool open_back = !pattern.empty() && pattern.back() == '*';
>   if (open_back) pattern.remove_suffix(1);
>   if (open_front && open_back) return name.find(pattern) != std::string_view::npos;
>   if (open_front) return name.ends_with(pattern);
>   if (open_back) return name.starts_with(pattern);
>   return name == pattern;
> }
>
> [[noreturn]] void table_error(std::string_view what, std::string_view a, std::string_view b) {
>   std::fprintf(stderr, "fieldgeom: STEP entity table: %.*s %.*s %.*s\n",
>                static_cast<int>(what.size()), what.data(), static_cast<int>(a.size()), a.data(),
>                static_cast<int>(b.size()), b.data());
>   std::abort();
> }
>
> }  // namespace
>
> const Schema& Schema::get() {
>   static const Schema schema;
>   return schema;
> }
>
> Schema::Schema() {
>   entities_.resize(kEntCount);
>   for (std::size_t i = 0; i < kEntCount; ++i) {
>     entities_[i].name = kEntities[i].name;
>     by_name_.emplace(entities_[i].name, static_cast<Ent>(i));
>   }
>   for (std::size_t i = 0; i < kEntCount; ++i) {
>     EntityInfo& e = entities_[i];
>     for (std::string_view s : words(kEntities[i].supers)) {
>       const auto it = by_name_.find(s);
>       if (it == by_name_.end()) table_error("unknown supertype", s, e.name);
>       e.supers.push_back(it->second);
>     }
>     for (std::string_view a : words(kEntities[i].attrs)) {
>       if (a.ends_with('?')) a.remove_suffix(1);
>       e.attrs.push_back(a);
>     }
>     // Only the geometry roles apply to a type of the table. The other patterns are for names
>     // the table does not hold.
>     for (const RawClass& c : kClasses) {
>       if (c.role != Role::Ignored && matches(c.pattern, e.name)) {
>         e.role = c.role;
>         e.label = c.label;
>         break;
>       }
>     }
>   }
>   // Layout: supertypes first, in the order they are declared, each one once, then the type.
>   for (std::size_t i = 0; i < kEntCount; ++i) {
>     std::vector<Ent> order;
>     std::vector<std::pair<Ent, std::size_t>> stack{{static_cast<Ent>(i), 0}};
>     while (!stack.empty()) {
>       auto& [ent, next] = stack.back();
>       const EntityInfo& info = entities_[static_cast<std::size_t>(ent)];
>       if (next < info.supers.size()) {
>         const Ent super = info.supers[next++];
>         if (stack.size() > kEntCount) table_error("supertypes form a cycle at", info.name, "");
>         stack.emplace_back(super, 0);
>         continue;
>       }
>       bool seen = false;
>       for (Ent o : order) seen = seen || o == ent;
>       if (!seen) order.push_back(ent);
>       stack.pop_back();
>     }
>     EntityInfo& e = entities_[i];
>     std::uint16_t offset = 0;
>     for (Ent o : order) {
>       e.layout.emplace_back(o, offset);
>       offset =
>           static_cast<std::uint16_t>(offset + entities_[static_cast<std::size_t>(o)].attrs.size());
>       const auto bit = static_cast<std::size_t>(o);
>       e.ancestors[bit / 64] |= std::uint64_t{1} << (bit % 64);
>     }
>   }
> }
>
> Ent Schema::find(std::string_view name) const {
>   const auto it = by_name_.find(name);
>   return it == by_name_.end() ? Ent::None : it->second;
> }
>
> int Schema::offset(Ent type, Ent owner) const {
>   for (const auto& [ent, off] : info(type).layout) {
>     if (ent == owner) return off;
>   }
>   return -1;
> }
>
> Attr Schema::attr(Ent owner, std::string_view name) const {
>   const EntityInfo& e = info(owner);
>   for (std::size_t i = 0; i < e.attrs.size(); ++i) {
>     if (e.attrs[i] == name) return {owner, static_cast<std::uint16_t>(i)};
>   }
>   table_error("no attribute", name, e.name);
> }
>
> Role Schema::classify(std::string_view name, std::string_view* label) const {
>   const Ent e = find(name);
>   if (e != Ent::None) {
>     if (label != nullptr) *label = info(e).label;
>     return info(e).role;
>   }
>   for (const RawClass& c : kClasses) {
>     if (matches(c.pattern, name)) {
>       if (label != nullptr) *label = c.label;
>       return c.role;
>     }
>   }
>   return Role::Unknown;
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[dot-attr()]] - `contains` [EXTRACTED]
- [[dot-classify()_1]] - `contains` [EXTRACTED]
- [[dot-find()_4]] - `contains` [EXTRACTED]
- [[dot-offset()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[RawClass]] - `contains` [EXTRACTED]
- [[RawEntity]] - `contains` [EXTRACTED]
- [[SchemaSchema()]] - `contains` [EXTRACTED]
- [[Schemaget()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[entity_table.inc]] - `imports` [EXTRACTED]
- [[matches()]] - `contains` [EXTRACTED]
- [[schema.h]] - `imports` [EXTRACTED]
- [[table_error()]] - `contains` [EXTRACTED]
- [[words()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan