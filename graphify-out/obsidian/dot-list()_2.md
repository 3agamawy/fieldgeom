---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 213"
location: "L199"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# .list()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:199](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:199)

```cpp
  std::vector<double> list(std::string_view name) {
    std::vector<double> out;
    need(name);
    need("(");
    do {
      out.push_back(number(""));
    } while (good_ && take(","));
    need(")");
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-need()]] - `calls` [EXTRACTED]
- [[dot-number()_2]] - `calls` [EXTRACTED]
- [[dot-take()_3]] - `calls` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]
- [[string_view_16]] - `references` [EXTRACTED]
- [[vector_61]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213