---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 213"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# .number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:192](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:192)

```cpp
  double number(std::string_view name) {
    need(name);
    double v = 0.0;
    read(v);
    good_ = good_ && std::isfinite(v) && std::fabs(v) < 1e12;
    return good_ ? v : 0.0;
  }
```
<!-- context:end -->

## Connections
- [[dot-list()_2]] - `calls` [EXTRACTED]
- [[dot-need()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]
- [[fine()]] - `calls` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[plain()_1]] - `calls` [EXTRACTED]
- [[string_view_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213