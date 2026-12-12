---
source_file: "src/step/reader_units.cpp"
type: "code"
community: "Community 284"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# lower()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_units.cpp]] · [src/step/reader_units.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_units.cpp:30)

```cpp
std::string lower(std::string_view s) {
  std::string out(s);
  for (char& c : out) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Readerunit_factor()]] - `calls` [EXTRACTED]
- [[reader_units.cpp]] - `contains` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]
- [[string_view_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284