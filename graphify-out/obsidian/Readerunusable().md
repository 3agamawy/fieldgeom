---
source_file: "src/step/reader.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L345"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::unusable()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::unusable` · in [[reader.cpp]] · [src/step/reader.cpp:345](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:345)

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
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan