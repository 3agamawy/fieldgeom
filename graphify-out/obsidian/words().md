---
source_file: "src/step/schema.cpp"
type: "code"
community: "Schema Classification"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Schema_Classification
---

# words()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[schema.cpp]] · [src/step/schema.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/schema.cpp:35)

```cpp
std::vector<std::string_view> words(std::string_view text) {
  std::vector<std::string_view> out;
  std::size_t i = 0;
  while (i < text.size()) {
    while (i < text.size() && text[i] == ' ') ++i;
    std::size_t j = i;
    while (j < text.size() && text[j] != ' ') ++j;
    if (j > i) out.push_back(text.substr(i, j - i));
    i = j;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[SchemaSchema()]] - `calls` [EXTRACTED]
- [[schema.cpp]] - `contains` [EXTRACTED]
- [[string_view_17]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Schema_Classification