---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 213"
location: "L225"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# .index()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:225](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:225)

```cpp
  // A number from 1 to `count`, as an index.
  std::uint32_t index(std::string_view letter, std::size_t count) {
    need(letter);
    std::uint32_t v = 0;
    read(v);
    good_ = good_ && v >= 1 && v <= count;
    return good_ ? v - 1 : 0;
  }
```
<!-- context:end -->

## Connections
- [[dot-need()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]
- [[size_t_29]] - `references` [EXTRACTED]
- [[string_view_13]] - `references` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_213