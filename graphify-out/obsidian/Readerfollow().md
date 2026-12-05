---
source_file: "src/step/reader.cpp"
type: "code"
community: "Reader Main Pass"
location: "L298"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Main_Pass
---

# Reader::follow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::follow` · in [[reader.cpp]] · [src/step/reader.cpp:298](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:298)

```cpp
Inst Reader::follow(Inst from, Attr a, std::string_view effect) {
  const Inst t = follow_optional(from, a, effect);
  if (t == kNoInst) {
    diag(Severity::Error, "step.invalid_instance", from,
         label(from) + " has no reference where its " + std::string(schema_.attr_name(a)) +
             " should be",
         std::string(effect));
    reported(from);
  }
  return t == kFailed ? kNoInst : t;
}
```
<!-- context:end -->

## Connections
- [[dot-attr_name()]] - `calls` [INFERRED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow_optional()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[Attr]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Main_Pass