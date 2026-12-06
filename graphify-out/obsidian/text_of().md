---
source_file: "apps/fg/model.cpp"
type: "code"
community: "Community 172"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# text_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fgmodel.cpp]] · [apps/fg/model.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.cpp:17)

```cpp
// The shortest text that reads back as the same number.
std::string text_of(double v) {
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[edited()_1]] - `calls` [EXTRACTED]
- [[fgmodel.cpp]] - `contains` [EXTRACTED]
- [[string_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172