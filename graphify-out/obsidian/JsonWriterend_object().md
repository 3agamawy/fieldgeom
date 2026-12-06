---
source_file: "src/core/json.cpp"
type: "code"
community: "Community 16"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_16
---

# JsonWriter::end_object()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::end_object` · in [[json.cpp]] · [src/core/json.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:128)

```cpp
JsonWriter& JsonWriter::end_object() {
  close('}');
  return *this;
}
```
<!-- context:end -->

## Connections
- [[dot-close()]] - `calls` [EXTRACTED]
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_16