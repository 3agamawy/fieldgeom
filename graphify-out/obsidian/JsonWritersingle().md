---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# JsonWriter::single()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::single` · in [[json.cpp]] · [src/core/json.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:174)

```cpp
JsonWriter& JsonWriter::single(double value) {
  before_value();
  float narrow = static_cast<float>(value);
  if (!std::isfinite(narrow)) {
    out_ += "null";
    return *this;
  }
  if (narrow == 0.0f) narrow = 0.0f;
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, narrow).ptr;
  out_.append(buffer, end);
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-before_value()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping