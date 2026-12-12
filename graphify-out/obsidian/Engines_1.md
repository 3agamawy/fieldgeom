---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# Engines

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:104](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:104)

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
- [[dot-Engines()]] - `method` [EXTRACTED]
- [[Engine_3]] - `references` [EXTRACTED]
- [[card]] - `defines` [EXTRACTED]
- [[field_apart_test.cpp]] - `contains` [EXTRACTED]
- [[plain_2]] - `defines` [EXTRACTED]
- [[shared_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105