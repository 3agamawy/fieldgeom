---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L701"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# .cancelled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:701](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:701)

```cpp
  bool cancelled() const override { return cancel_after_ >= 0 && polls_++ >= cancel_after_; }
```
<!-- context:end -->

## Connections
- [[RecordingJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers