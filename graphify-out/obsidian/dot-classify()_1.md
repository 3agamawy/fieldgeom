---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .classify()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::classify` · in [[schema.h]] · [src/step/schema.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:79)

```cpp
  // The role of a type name, in the table or not, and its label when it has one.
  Role classify(std::string_view name, std::string_view* label = nullptr) const;
```

Defined at [src/step/schema.cpp:151](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:151):

```cpp
Role Schema::classify(std::string_view name, std::string_view* label) const {
  const Ent e = find(name);
  if (e != Ent::None) {
    if (label != nullptr) *label = info(e).label;
    return info(e).role;
  }
  for (const RawClass& c : kClasses) {
    if (matches(c.pattern, name)) {
      if (label != nullptr) *label = c.label;
      return c.role;
    }
  }
  return Role::Unknown;
}
```
<!-- context:end -->

## Connections
- [[dot-account()]] - `calls` [INFERRED]
- [[dot-find()_4]] - `calls` [INFERRED]
- [[Readeris_view()]] - `calls` [INFERRED]
- [[Readerrole()]] - `calls` [INFERRED]
- [[Role]] - `references` [EXTRACTED]
- [[Schema]] - `method` [EXTRACTED]
- [[matches()]] - `calls` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan