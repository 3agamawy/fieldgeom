---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L614"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# ServiceCardTest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:614](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:614)

```cpp
// The service with the card, allowed what the bracket's bricks take whole.
class ServiceCardTest : public ServiceTest {
 protected:
  void configure(fg::service::Config& config) override {
    config.gpu = true;
    config.gpu_memory = bricks_of("bracket.stp");
  }
};
```
<!-- context:end -->

## Connections
- [[dot-configure()_1]] - `method` [EXTRACTED]
- [[ServiceTest]] - `inherits` [EXTRACTED]
- [[TEST_F()]] - `references` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43