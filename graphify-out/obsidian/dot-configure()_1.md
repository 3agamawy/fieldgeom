---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L607"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .configure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:607](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:607)

```cpp
  void configure(fg::service::Config& config) override {
    config.gpu = true;
    config.gpu_memory = bricks_of("bracket.stp");
  }
```
<!-- context:end -->

## Connections
- [[Config]] - `references` [EXTRACTED]
- [[ServiceCardTest]] - `method` [EXTRACTED]
- [[bricks_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43