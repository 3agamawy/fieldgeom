---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::label` · in [[reader.cpp]] · [src/step/reader.cpp:277](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:277)

```cpp
std::string Reader::label(Inst i) const {
  const Ent p = principal_[i];
  const std::string name = p != Ent::None && file_.instances[i].complex
                               ? std::string(schema_.info(p).name)
                               : type_text(i);
  return name + " #" + std::to_string(id(i));
}
```
<!-- context:end -->

## Connections
- [[dot-info()_3]] - `calls` [EXTRACTED]
- [[dot-type_text()]] - `calls` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records