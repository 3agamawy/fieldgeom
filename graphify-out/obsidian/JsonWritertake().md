---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L212"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# JsonWriter::take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::take` · in [[json.cpp]] · [src/core/json.cpp:212](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:212)

```cpp
std::string JsonWriter::take() {
  std::string out = std::move(out_);
  out += '\n';
  out_.clear();
  levels_.clear();
  after_key_ = false;
  return out;
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]
- [[string_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping