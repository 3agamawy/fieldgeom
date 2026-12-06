---
source_file: "src/core/json.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L206"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# JsonWriter::null()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::null` · in [[json.cpp]] · [src/core/json.cpp:206](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:206)

```cpp
JsonWriter& JsonWriter::null() {
  before_value();
  out_ += "null";
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-before_value()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders