---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L331"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::follow_item()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::follow_item` · in [[reader.cpp]] · [src/step/reader.cpp:331](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:331)

```cpp
Inst Reader::follow_item(Inst from, Attr a, const Value& v, std::string_view effect) {
  const Inst t = target(&v);
  if (t != kNoInst) return t;
  const std::string where = label(from) + ": its " + std::string(schema_.attr_name(a));
  if (v.kind == ValueKind::Ref) {
    diag(Severity::Error, "step.dangling_reference", from,
         where + " refers to #" + std::to_string(v.ref) +
             ", which the file does not define or which could not be read",
         std::string(effect));
  } else {
    diag(Severity::Error, "step.invalid_instance", from,
         where + " holds something that is not a reference", std::string(effect));
  }
  reported(from);
  return kNoInst;
}
```
<!-- context:end -->

## Connections
- [[dot-attr_name()]] - `calls` [INFERRED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-target()]] - `calls` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records