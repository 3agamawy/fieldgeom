---
source_file: "src/step/reader.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::follow_optional()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::follow_optional` · in [[reader.cpp]] · [src/step/reader.cpp:315](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:315)

```cpp
// kNoInst: the attribute is left out. kFailed: it is there and leads nowhere (reported).
Inst Reader::follow_optional(Inst from, Attr a, std::string_view effect) {
  const Value* v = get(from, a);
  if (v == nullptr || v->kind != ValueKind::Ref) return kNoInst;
  const Inst t = target(v);
  if (t != kNoInst) return t;
  diag(Severity::Error, "step.dangling_reference", from,
       label(from) + ": its " + std::string(schema_.attr_name(a)) + " refers to #" +
           std::to_string(v->ref) + ", which the file does not define or which could not be read",
       std::string(effect));
  reported(from);
  return kFailed;
}
```
<!-- context:end -->

## Connections
- [[dot-attr_name()]] - `calls` [INFERRED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-target()]] - `calls` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan