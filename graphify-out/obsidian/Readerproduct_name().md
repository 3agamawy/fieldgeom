---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Community 184"
location: "L426"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# Reader::product_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::product_name` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:426](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:426)

```cpp
std::string Reader::product_name(Inst pd) {
  constexpr std::string_view effect = "the product is read without its name";
  const Inst formation = follow(pd, a_.formation, effect);
  const Inst product = formation == kNoInst ? kNoInst : follow(formation, a_.of_product, effect);
  if (product == kNoInst) return {};
  use(formation);
  use(product);
  std::string name(text(get(product, a_.product_name)));
  if (name.empty()) name = std::string(text(get(product, a_.product_id)));
  return name;
}
```
<!-- context:end -->

## Connections
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-get()_4]] - `calls` [EXTRACTED]
- [[dot-text()_1]] - `calls` [EXTRACTED]
- [[dot-use()_6]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184