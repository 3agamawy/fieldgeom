---
source_file: "src/core/json.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# JsonWriter::flag()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::flag` · in [[json.cpp]] · [src/core/json.cpp:200](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:200)

```cpp
JsonWriter& JsonWriter::flag(bool value) {
  before_value();
  out_ += value ? "true" : "false";
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-before_value()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders