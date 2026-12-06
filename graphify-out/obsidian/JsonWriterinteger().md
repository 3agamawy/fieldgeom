---
source_file: "src/core/json.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L188"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# JsonWriter::integer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::integer` · in [[json.cpp]] · [src/core/json.cpp:188](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:188)

```cpp
JsonWriter& JsonWriter::integer(std::int64_t value) {
  before_value();
  out_ += std::to_string(value);
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-before_value()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders