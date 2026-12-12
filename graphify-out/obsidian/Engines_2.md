---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L214"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# Engines

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:214](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:214)

```cpp
struct Engines {
  std::shared_ptr<fg::api::Engine> plain = fg::api::Engine::create();
  std::shared_ptr<fg::api::Engine> card;
  Engines() {
    fg::api::EngineConfig with;
    with.threads = 4;
    with.gpu = true;
    card = fg::api::Engine::create(with);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Engines()_1]] - `method` [EXTRACTED]
- [[Engine_11]] - `references` [EXTRACTED]
- [[card_1]] - `defines` [EXTRACTED]
- [[plain_4]] - `defines` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301