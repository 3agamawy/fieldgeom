---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# JsonWriter::separate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::separate` · in [[json.cpp]] · [src/core/json.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:84)

```cpp
void JsonWriter::separate() {
  if (levels_.empty()) return;
  Level& level = levels_.back();
  if (!level.empty) out_ += level.one_line ? ", " : ",";
  if (!level.one_line) {
    out_ += '\n';
    out_.append(2 * levels_.size(), ' ');
  }
  level.empty = false;
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping