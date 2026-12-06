---
source_file: "src/step/schema.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# matches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.cpp]] · [src/step/schema.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:49)

```cpp
// A pattern is a name that may begin or end with '*'.
bool matches(std::string_view pattern, std::string_view name) {
  const bool open_front = !pattern.empty() && pattern.front() == '*';
  if (open_front) pattern.remove_prefix(1);
  const bool open_back = !pattern.empty() && pattern.back() == '*';
  if (open_back) pattern.remove_suffix(1);
  if (open_front && open_back) return name.find(pattern) != std::string_view::npos;
  if (open_front) return name.ends_with(pattern);
  if (open_back) return name.starts_with(pattern);
  return name == pattern;
}
```
<!-- context:end -->

## Connections
- [[dot-classify()_1]] - `calls` [EXTRACTED]
- [[SchemaSchema()]] - `calls` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan