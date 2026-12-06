---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# JsonWriter::begin_array()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::begin_array` · in [[json.cpp]] · [src/core/json.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:110)

```cpp
JsonWriter& JsonWriter::begin_array(bool on_one_line) {
  before_value();
  out_ += '[';
  levels_.push_back({on_one_line || (!levels_.empty() && levels_.back().one_line), true});
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-before_value()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping