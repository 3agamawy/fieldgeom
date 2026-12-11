---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# .skip()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:234](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:234)

```cpp
  void skip() {
    while (!s_.empty() && s_.front() == ' ') s_.remove_prefix(1);
  }
```
<!-- context:end -->

## Connections
- [[dot-done()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[dot-take()_3]] - `calls` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243