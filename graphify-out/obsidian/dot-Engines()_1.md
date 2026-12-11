---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 374"
location: "L217"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_374
---

# .Engines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:217](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:217)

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
- [[Engines_2]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_374