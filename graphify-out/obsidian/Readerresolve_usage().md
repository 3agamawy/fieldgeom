---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L488"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::resolve_usage()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::resolve_usage` · in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:488](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:488)

```cpp
void Reader::resolve_usage(Inst usage) {
  Usage u;
  const Inst relating = follow(usage, a_.relating, kNoUse);
  const Inst related = relating == kNoInst ? kNoInst : follow(usage, a_.related, kNoUse);
  if (related != kNoInst) {
    const Inst bad = !is(relating, Ent::PRODUCT_DEFINITION)  ? relating
                     : !is(related, Ent::PRODUCT_DEFINITION) ? related
                                                             : kNoInst;
    if (bad != kNoInst) {
      diag(Severity::Error, "step.unexpected_type", bad,
           label(bad) + " stands where the definition of a product is needed", std::string(kNoUse));
      reported(bad);
      unusable(usage, bad == relating ? a_.relating : a_.related, bad, kNoUse);
    } else {
      u.parent = component_for_product(relating);
      u.child = component_for_product(related);
      u.valid = true;
      use(usage);
    }
  }
  usages_.emplace(usage, u);
}
```
<!-- context:end -->

## Connections
- [[dot-component_for_product()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan