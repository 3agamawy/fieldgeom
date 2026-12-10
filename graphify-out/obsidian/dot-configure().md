---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 230"
location: "L343"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .configure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:343](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:343)

```cpp
  void configure(fg::service::Config& config) override {
    config.overlap_check = fg::brep::OverlapCheck::Freeform;
  }
```
<!-- context:end -->

## Connections
- [[Config]] - `references` [EXTRACTED]
- [[ServiceFreeformCheckTest]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230