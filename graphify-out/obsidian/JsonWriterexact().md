---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L165"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# JsonWriter::exact()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::exact` · in [[json.cpp]] · [src/core/json.cpp:165](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:165)

```cpp
JsonWriter& JsonWriter::exact(double value) {
  if (value == 0.0 && std::signbit(value)) {
    before_value();
    out_ += "-0";
    return *this;
  }
  return number(value);
}
```
<!-- context:end -->

## Connections
- [[dot-before_value()]] - `calls` [EXTRACTED]
- [[dot-number()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping