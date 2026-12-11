---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L264"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# Engines

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:264](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:264)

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
- [[dot-Engines()_2]] - `method` [EXTRACTED]
- [[Engine_15]] - `references` [EXTRACTED]
- [[card_3]] - `defines` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[plain_4]] - `defines` [EXTRACTED]
- [[shared_ptr_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67