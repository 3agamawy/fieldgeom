---
source_file: "tests/field_apart_test.cpp"
type: "code"
community: "Community 105"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_105
---

# .Engines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[field_apart_test.cpp]] · [tests/field_apart_test.cpp:107](vscode://file/C:/Users/3agamawy/fieldgeom/tests/field_apart_test.cpp:107)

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
- [[Engines_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_105