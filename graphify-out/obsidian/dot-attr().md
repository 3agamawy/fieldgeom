---
source_file: "src/step/schema.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .attr()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Schema::attr` · in [[schema.h]] · [src/step/schema.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.h:75)

```cpp
  // The attribute `name` declared by `owner`. Stops the program when there is none: that is a
  // mistake in the reader, not in a file.
  Attr attr(Ent owner, std::string_view name) const;
```

Defined at [src/step/schema.cpp:143](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:143):

```cpp
Attr Schema::attr(Ent owner, std::string_view name) const {
  const EntityInfo& e = info(owner);
  for (std::size_t i = 0; i < e.attrs.size(); ++i) {
    if (e.attrs[i] == name) return {owner, static_cast<std::uint16_t>(i)};
  }
  table_error("no attribute", name, e.name);
}
```
<!-- context:end -->

## Connections
- [[Attr]] - `references` [EXTRACTED]
- [[AttrsAttrs()]] - `calls` [INFERRED]
- [[Ent]] - `references` [EXTRACTED]
- [[Schema]] - `method` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_5]] - `references` [EXTRACTED]
- [[table_error()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan