---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::flag()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::flag` · in [[reader.cpp]] · [src/step/reader.cpp:185](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:185)

```cpp
bool Reader::flag(const Value* v, bool& out) const {
  const std::string_view name = enum_text(v);
  if (name == "T") {
    out = true;
    return true;
  }
  if (name == "F") {
    out = false;
    return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-enum_text()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records