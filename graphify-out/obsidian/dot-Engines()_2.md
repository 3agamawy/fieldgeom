---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .Engines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:267)

```cpp
  Engines() {
    fg::api::EngineConfig with;
    with.threads = 4;
    with.gpu = true;
    card = fg::api::Engine::create(with);
  }
```
<!-- context:end -->

## Connections
- [[Engines]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67