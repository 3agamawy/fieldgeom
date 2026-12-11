---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# count_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:28)

```cpp
std::string count_of(std::size_t n, const char* one) {
  return std::to_string(n) + " " + one + (n == 1 ? "" : "s");
}
```
<!-- context:end -->

## Connections
- [[features.cpp]] - `contains` [EXTRACTED]
- [[size_t_48]] - `references` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]
- [[write_text()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53