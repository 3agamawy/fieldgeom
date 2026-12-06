---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# JsonWriter::key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::key` · in [[json.cpp]] · [src/core/json.cpp:138](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:138)

```cpp
JsonWriter& JsonWriter::key(std::string_view name) {
  separate();
  append_string(out_, name);
  out_ += ": ";
  after_key_ = true;
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-separate()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[append_string()_1]] - `calls` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping