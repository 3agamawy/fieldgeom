---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:195](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:195)

```cpp
  bool take(std::string_view word) {
    skip();
    if (!s_.starts_with(word)) return false;
    s_.remove_prefix(word.size());
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-list()_2]] - `calls` [EXTRACTED]
- [[dot-need()]] - `calls` [EXTRACTED]
- [[dot-skip()]] - `calls` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243