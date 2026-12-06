---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Expected Face Loops"
location: "L697"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:697](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:697)

```cpp
  void report(std::string_view stage, double fraction) override {
    stages.emplace_back(stage);
    fractions.push_back(fraction);
  }
```
<!-- context:end -->

## Connections
- [[RecordingJob]] - `method` [EXTRACTED]
- [[string_view_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops