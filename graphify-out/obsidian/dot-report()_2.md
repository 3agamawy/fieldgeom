---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 108"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_108
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:42)

```cpp
  void report(std::string_view stage, double fraction) override {
    whole_.report(stage, from_ + (to_ - from_) * std::clamp(fraction, 0.0, 1.0));
  }
```
<!-- context:end -->

## Connections
- [[Share]] - `method` [EXTRACTED]
- [[string_view_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_108