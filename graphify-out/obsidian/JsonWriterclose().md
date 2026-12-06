---
source_file: "src/core/json.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# JsonWriter::close()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter::close` · in [[json.cpp]] · [src/core/json.cpp:117](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp:117)

```cpp
void JsonWriter::close(char bracket) {
  if (levels_.empty()) return;
  const Level level = levels_.back();
  levels_.pop_back();
  if (!level.one_line && !level.empty) {
    out_ += '\n';
    out_.append(2 * levels_.size(), ' ');
  }
  out_ += bracket;
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `method` [EXTRACTED]
- [[json.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders