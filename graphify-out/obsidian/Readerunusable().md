---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::unusable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::unusable` · in [[reader.cpp]] · [src/step/reader.cpp:348](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:348)

```cpp
void Reader::unusable(Inst i, Attr a, Inst because, std::string_view effect) {
  std::string what = "its " + std::string(schema_.attr_name(a));
  if (because != kNoInst) what += ", " + label(because) + ",";
  diag(Severity::Error, "step.unusable", i,
       label(i) + " cannot be used: " + what + " could not be read", std::string(effect));
  reported(i);
}
```
<!-- context:end -->

## Connections
- [[dot-attr_name()]] - `calls` [INFERRED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records