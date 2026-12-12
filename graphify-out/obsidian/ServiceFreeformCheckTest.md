---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L351"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# ServiceFreeformCheckTest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:351](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:351)

```cpp
// --overlap-check (plans/P6.md, item 4): the service gives its choice to the engine.
// box_overlapping.stp holds two boxes in one shell, with exact faces only.
class ServiceFreeformCheckTest : public ServiceTest {
 protected:
  void configure(fg::service::Config& config) override {
    config.overlap_check = fg::brep::OverlapCheck::Freeform;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-configure()]] - `method` [EXTRACTED]
- [[ServiceTest]] - `inherits` [EXTRACTED]
- [[TEST_F()]] - `references` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43