---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L168"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::number` · in [[reader.cpp]] · [src/step/reader.cpp:168](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:168)

```cpp
bool Reader::number(const Value* v, double& out) const {
  // A measure may be written with its type: LENGTH_MEASURE(25.4).
  for (int depth = 0; v != nullptr && v->kind == ValueKind::Typed && depth < 4; ++depth) {
    v = &file_.inner(*v);
  }
  if (v == nullptr) return false;
  if (v->kind == ValueKind::Real) {
    out = v->real;
    return true;
  }
  if (v->kind == ValueKind::Integer) {
    out = static_cast<double>(v->integer);
    return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-inner()]] - `calls` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records